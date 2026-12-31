#include <iostream>
#include <chrono>
#include "tokenizer.h"
#include <fstream>
using namespace std;


int runTrain(const char* argv[]);
int runEncode(const char* argv[]);
int runDecode(const char* argv[]);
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
        if(command == "decode" && argc == 4) return runDecode(argv);
                
    }catch(const exception& e){
        cerr << e.what() << endl;
        

        return 1;
    }
    printUsage(argv[0]);
    return 1;
     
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
    string text = readFile(corpusPath);
    auto start = chrono::steady_clock::now();
    auto rules = train(toTokens(text),nUnions);
    auto end = chrono::steady_clock::now();
    chrono::duration<double, milli> elapsed = end - start;
    cerr << "train: " << elapsed.count() << " ms\n";
    saveRules(rulesPath, rules);
    cout << "Rules saved: " << rules.size() << endl;
    return 0;
}

int runEncode(const char* argv[]){

    const string textPath = argv[2];
    
    const string rulesPath = argv[3];

    auto rules = loadRules(rulesPath);
    string text = readFile(textPath);
    Tokenizer tokenizer(loadRules(rulesPath));
    auto start = chrono::steady_clock::now();
    //auto encodedText = encode(text,rules);
    auto encodedText = tokenizer.encode(text);
    auto end = chrono::steady_clock::now();
    chrono::duration<double, milli> elapsed = end - start;
    cerr << "encoded: " << elapsed.count() << " ms\n";

    for(const auto& t : encodedText){
        cout << t << " ";
    }
    cout << '\n';

    return 0;
}

int runDecode(const char* argv[]){
    string tokenFilePath = argv[2];
    string rulesPath = argv[3];
    ifstream file(tokenFilePath, ios::binary);
    if(!file){
        throw runtime_error("Couldn't open this file path: " + tokenFilePath);
    }
    vector<int> tokens;
    int t;
    while (file >> t){
       tokens.push_back(t);
    }
    if(!file.eof()){
        throw runtime_error("Error reading the file");
    }   
    Tokenizer tokenizer(loadRules(rulesPath));
    auto start = chrono::steady_clock::now();
    auto decodedText = tokenizer.decode(tokens);
    //auto decodedText = decode(encodedText,rules);
    auto end = chrono::steady_clock::now();
    chrono::duration<double, milli> elapsed2 = end - start;
    cerr << "decoded: " << elapsed2.count() << " ms\n";
    cout << decodedText;
    cout << '\n';

    return 0;
}

void printUsage(const char* programName){
        cerr << "Correct usage:" << endl;
        cerr << programName << " train <corpusFile> <numberOfUnions> <rulesFile>" << endl;
        cerr << programName << " encode <textFile> <rulesFile>" << endl;
        cerr << programName << " decode <tokenFile> <rulesFile>" << endl;
}