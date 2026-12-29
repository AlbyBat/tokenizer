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
void saveRules(const string& path, const vector<pair<pair<int,int>, int>>& rules);
vector<pair<pair<int,int>, int>> loadRules(const string& path);
int runTrain(const char* argv[]);
int runEncode(const char* argv[]);
void printUsage(const char* programName);

int main(int argc, const char* argv[]){

    if(argc < 2){
        printUsage(argv[0]);
        return 1;
    }
    string command = argv[1];
    try{
        if(command == "train" && argc == 5) return runTrain(argv);
        if(command == "encode" && argc == 4) return runEncode(argv);
                
    }catch(const exception& e){
        cerr << e.what() << endl;
        printUsage(argv[0]);

        return 1;
    }
    printUsage(argv[0]);
    return 1;
     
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

void saveRules(const string& path, const vector<pair<pair<int,int>, int>>& rules){
    ofstream file(path);
    if(!file){
        throw runtime_error("Couldn't open this file path: " + path);
    }
    for(const auto& rule : rules){
        file << rule.first.first << ' ' << rule.first.second << ' '<< rule.second << '\n';
    }
}

vector<pair<pair<int,int>, int>> loadRules(const string& path){
    ifstream file(path, ios::binary);
    if(!file){
        throw runtime_error("Couldn't open this file path: " + path);
    }
    vector<pair<pair<int,int>, int>> rules;
    int a,b,id;
    while (file >> a >> b >> id){
        rules.push_back({{a,b},id});
    }
    if(!file.eof()){
        throw runtime_error("Error reading the file");
    }      
    return rules;
}

int runTrain(const char* argv[]){
    const string corpusPath = argv[2];
    int nUnions;

    nUnions = stoi(argv[3]);

    if(nUnions < 1){
        cerr << "Not a valid number of unions" << endl;
        return 1;
    }
    const string rulesPath = argv[4];
    auto rules = train(toTokens(readFile(corpusPath)),nUnions);
    saveRules(rulesPath, rules);
    cout << "Rules saved: " << rules.size() << endl;
    return 0;
}

int runEncode(const char* argv[]){

    const string textPath = argv[2];
    
    const string rulesPath = argv[3];

    auto rules = loadRules(rulesPath);
    auto encodedText = encode(readFile(textPath),rules);
    cerr << "Text encoded correctly: " << endl;
    for(const auto& t : encodedText){
        cout << t << " ";
    }
    cout << '\n';
    return 0;
}

void printUsage(const char* programName){
        cout << "Correct usage:" << endl;
        cout << programName << " train <corpusFile> <numberOfUnions> <rulesFile>" << endl;
        cout << programName << " encode <textFile> <rulesFile>" << endl;
}