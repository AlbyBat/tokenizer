#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>
using namespace std;

vector<int> toTokens(const string& text);
map<pair<int,int>, int> countPairs(const vector<int>& tokens);
vector<int> mergePair(const vector<int>& tokens, pair<int,int> tokenPair, int newId);
vector<pair<pair<int,int>, int>> train(vector<int> tokens, int numMerges);
string decode(const vector<int>& tokens, const vector<pair<pair<int,int>, int>>& rules);
vector<int> encode(const string& text, const vector<pair<pair<int,int>, int>>& rules);
string readFile(const string& path);

int main(int argc, const char* argv[]){

    if(argc != 3){
        cerr << "Correct usage:" << endl;
        cerr << argv[0] <<" <file> <number of unions>" << endl;
        return 1;
    }
    int nUnions = 0;
    try{
    nUnions = stoi(argv[2]);
    }catch(const exception& e){
        cerr << e.what() << endl;
        return 1;
    }
    if(nUnions < 1){
        cerr << "Not a valid number of unions" << endl;
        return 1;
    }
    string text;
    try{
        text = readFile(argv[1]);
    }catch(const exception& e){
        cerr << e.what() << endl;
        return 1;
    }
    cout << "Read bytes: " << text.size() << endl;



    const string test = "aaabdaaabac";
    vector<int> tokens = toTokens(test);
    cout << "Step 1: convert text to tokens" << endl;
    for(size_t i = 0; i < tokens.size(); i++){
        cout << tokens.at(i) << " "; 
    }
    cout << endl;
    cout << "Step 2: count adjacent pairs" << endl;
    for(const auto& [tokenPair,count] : countPairs(tokens))
    cout << tokenPair.first  << " " << tokenPair.second << " Count: " << count << endl;
    cout << "Step 3: replace pair 97 97 with 256" << endl;
    vector<int> merged = mergePair(tokens,{97,97},256);
    for(size_t i = 0; i < merged.size(); i++){
        cout << merged.at(i) << " "; 
    }
    cout << endl << "Step 4: train" << endl;
    vector<pair<pair<int,int>, int>> rules = train(tokens,3);
    for(const auto& r : rules){
        cout << r.first.first << " " << r.first.second << " --> " << r.second << endl;
    }
    vector<int> encoded = tokens;
    for (const auto& r : rules) {
    encoded = mergePair(encoded, r.first, r.second);
    }
    cout << endl << "Step 5: decode" << endl;
    cout << decode(encoded, rules) << endl;
    string sentence = "café aaab déjà vu";
    cout << (decode(encode(sentence, rules), rules) == sentence) << endl;
    return 0;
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

vector<pair<pair<int,int>, int>> train(vector<int> tokens, int numMerges){
    int newId = 256;
    vector<pair<pair<int,int>, int>> rules;
    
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

string decode(const vector<int>& tokens, const vector<pair<pair<int,int>, int>>& rules){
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

vector<int> encode(const string& text, const vector<pair<pair<int,int>, int>>& rules){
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