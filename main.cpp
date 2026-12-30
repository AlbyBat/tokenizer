#include <iostream>
#include "tokenizer.h"
using namespace std;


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
        cerr << "Correct usage:" << endl;
        cerr << programName << " train <corpusFile> <numberOfUnions> <rulesFile>" << endl;
        cerr << programName << " encode <textFile> <rulesFile>" << endl;
}