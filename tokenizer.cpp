#include "tokenizer.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <queue>
#include <functional>
using namespace std;

static std::uint64_t key(int a, int b){
    return (uint64_t(a) << 32) | b;
}

Tokenizer::Tokenizer(const vector<Rule>& rules): rules_(rules), vocab_(256){
    for(int i = 0; i < 256; i++){
        vocab_[i] = string(1, static_cast<char>(i));
    }

    for (const auto& r : rules) {
        if(!(r.second == static_cast<int>(vocab_.size()) && r.first.first < r.second && r.first.second < r.second)){
            throw runtime_error("Error creating tokenizer class");
        }
        const string vocab1 = vocab_.at(r.first.first);
        const string vocab2 = vocab_.at(r.first.second);
        vocab_.push_back(vocab1 + vocab2);
        merges_[key(r.first.first, r.first.second)] = r.second;
    }
}

string Tokenizer::decode(const vector<int>& tokens) const{
    string text;
    for (int t : tokens) {
        text.append(vocab_.at(t));
    }
    return text;
}

vector<int> Tokenizer::encode(const std::string& text) const{
    auto tokens = toTokens(text);
    if(tokens.empty()) return tokens;
    vector<int> prev(tokens.size());
    vector<int> next(tokens.size());
    int n = static_cast<int>(tokens.size());
    for(int i = 0; i < n;i++){
        prev.at(i) = i-1;
        next.at(i) = i+1;
    }
    next.back() = -1;

    using Candidate = pair<int,int>;   
    priority_queue<Candidate, vector<Candidate>, greater<Candidate>> pq;

    auto add = [&](int i) {
        if(next[i] == -1) return;
        auto it = merges_.find(key(tokens[i],tokens[next[i]]));
        if (it != merges_.end()) {
            pq.push({it->second,i});
        }
    };

    for(int i = 0; i < n-1;i++){
        add(i);
    }
    
    while (!pq.empty()) {
        auto [id, i] = pq.top();
        pq.pop();
        if (tokens[i] == -1 || next[i] == -1) continue;
        auto it = merges_.find(key(tokens[i], tokens[next[i]]));
        if (it == merges_.end() || it->second != id) continue;
        int j = next[i];

        tokens[i] = id;
        tokens[j] = -1;
        next[i] = next[j];
        if (next[i] != -1) {
            prev[next[i]] = i;
        }
        add(i);
        if(prev[i] != -1){
            add(prev[i]);
        }
    }
    
    vector<int> result;
    for(const auto& t : tokens){
        if(t != -1){
            result.push_back(t);
        }
    }

    return result;
}

vector<int> toTokens(const std::string& text){
    vector<int> tokens;
    for(unsigned char i: text){
        tokens.push_back(i);
    }
    return tokens;
}

map<pair<int,int>, int> countPairs(const vector<int>& tokens){
    map<pair<int,int>, int> counts;
    for(size_t i = 0; i + 1 < tokens.size(); i++){
            counts[{tokens.at(i), tokens.at(i+1)}]++;
    }
    return counts;
}

vector<int> mergePair(const vector<int>& tokens, pair<int,int> tokenPair, int newId){
    vector<int> merged;
    size_t i = 0;
    while(i < tokens.size()){
        if(i + 1 < tokens.size() && tokens.at(i) == tokenPair.first && tokens.at(i+1) == tokenPair.second){
            merged.push_back(newId);
            i+=2;
        }else{
            merged.push_back(tokens.at(i));
            i++;
        }
    }
    return merged;
}

vector<Rule> train(vector<int> tokens, int numMerges){
    int newId = 256;
    vector<Rule> rules;
    
    for (int n = 0; n < numMerges; n++) {
    auto pairCounts = countPairs(tokens);

    pair<int,int> best;
    int maxCount = 0;
    for (const auto& [tokenPair, count] : pairCounts) {
        if(count > maxCount) {
            maxCount = count;
            best = tokenPair;
        }
    }
    if(maxCount < 2)break;

    tokens = mergePair(tokens, best, newId);
    rules.push_back({best,newId});
    newId++;
    }

    return rules;
}

string decode(const vector<int>& tokens, const vector<Rule>& rules){
    map<int, string> vocab;

    for(int i = 0; i < 256; i++){
        vocab[i] = string(1, static_cast<char>(i));
    }

    for (const auto& r : rules) {
        vocab[r.second] = vocab[r.first.first] + vocab[r.first.second];
    }

    string text;
    for (int t : tokens) {
        text.append(vocab[t]);
    }
    return text;
}

vector<int> encode(const string& text, const vector<Rule>& rules){
    auto tokens = toTokens(text);
    for(const auto& r : rules){
        tokens = mergePair(tokens,r.first, r.second);
    }
    return tokens;
}

string readFile(const string& path){
    ifstream file(path, ios::binary);
    if(!file){
        throw runtime_error("Couldn't open this file path: " + path);
    }
    stringstream content;                 
    content << file.rdbuf();   
    return content.str();
}

void saveRules(const string& path, const vector<Rule>& rules){
    ofstream file(path);
    if(!file){
        throw runtime_error("Couldn't open this file path: " + path);
    }
    for(const auto& rule : rules){
        file << rule.first.first << ' ' << rule.first.second << ' '<< rule.second << '\n';
    }
}

vector<Rule> loadRules(const string& path){
    ifstream file(path, ios::binary);
    if(!file){
        throw runtime_error("Couldn't open this file path: " + path);
    }
    vector<Rule> rules;
    int a,b,id;
    string line;
    int numLine = 0;
    while (getline(file, line)) {
        ++numLine;
        istringstream fields(line);   
        if (!(fields >> a >> b >> id)) {
            throw runtime_error("Error reading the line from the file" + to_string(numLine));
        }
        rules.push_back({{a,b},id}); 
        string extra;
        if((fields >> extra)){
            throw runtime_error("Malformed line: " + to_string(numLine));
        }
    }
    if(file.bad()){
        throw runtime_error("Error reading the file");
    }      
    return rules;
}

