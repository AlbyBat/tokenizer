#include <iostream>
#include <vector>
#include <map>
#include <string>
using namespace std;

vector<int> aToken(const string& testo);
map<pair<int,int>, int> contaCoppie(const vector<int>& token);
vector<int> unisci(const vector<int>& token, pair<int,int> coppia, int nuovoId);
vector<pair<pair<int,int>, int>> addestra(vector<int> token, int numUnioni);
string decodifica(const vector<int>& token, const vector<pair<pair<int,int>, int>>& regole);
vector<int> codifica(const string& testo, const vector<pair<pair<int,int>, int>>& regole);

int main(void){
    const string test = "aaabdaaabac";
    vector<int> token = aToken(test);
    cout << "Primo passaggio:" << endl;
    for(size_t i = 0; i < token.size(); i++){
        cout << token.at(i) << " "; 
    }
    cout << endl;
    cout << "Secondo passaggio:" << endl;
    for(const auto& [coppia,quante] : contaCoppie(token))
    cout << coppia.first  << " " << coppia.second << " Quante:" << quante << endl;
    cout << "Terzo passaggio: sostituisci la coppia 97 97 con 256" << endl;
    vector<int> unito = unisci(token,{97,97},256);
    for(size_t i = 0; i < unito.size(); i++){
        cout << unito.at(i) << " "; 
    }
    cout << endl << "Quarto passaggio: addestra" << endl;
    vector<pair<pair<int,int>, int>> regole = addestra(token,3);
    for(const auto& r : regole){
        cout << r.first.first << " " << r.first.second << " --> " << r.second << endl;
    }
    vector<int> codificato = token;
    for (const auto& r : regole) {
    codificato = unisci(codificato, r.first, r.second);
    }
    cout << endl << "Quinto passaggio: decodifica" << endl;
    cout << decodifica(codificato, regole) << endl;
    string frase = "però aaab è già qui";
    cout << (decodifica(codifica(frase, regole), regole) == frase) << endl;
    return 0;
}


vector<int> aToken(const std::string& testo){
    vector<int> token;
    for(unsigned char i: testo){
        token.push_back(i);
    }
    return token;
}

map<pair<int,int>, int> contaCoppie(const vector<int>& token){
    map<pair<int,int>, int> coppie;
    for(size_t i = 0; i + 1 < token.size(); i++){
            coppie[{token.at(i), token.at(i+1)}]++;
    }
    return coppie;
}

vector<int> unisci(const vector<int>& token, pair<int,int> coppia, int nuovoId){
    vector<int> unito;
    size_t i = 0;
    while(i < token.size()){
        if(i + 1 < token.size() && token.at(i) == coppia.first && token.at(i+1) == coppia.second){
            unito.push_back(nuovoId);
            i+=2;
        }else{
            unito.push_back(token.at(i));
            i++;
        }
    }
    return unito;
}

vector<pair<pair<int,int>, int>> addestra(vector<int> token, int numUnioni){
    int nuovoId = 256;
    vector<pair<pair<int,int>, int>> regole;
    
    for (int n = 0; n < numUnioni; n++) {
    auto numCoppie = contaCoppie(token);

    pair<int,int> migliore;
    int massimo = 0;
    for (const auto& [coppia, quante] : numCoppie) {
        if(quante > massimo) {
            massimo = quante;
            migliore = coppia;
        }
    }
    if(massimo < 2)break;

    token = unisci(token, migliore, nuovoId);
    regole.push_back({migliore,nuovoId});
    nuovoId++;
    }

    return regole;
}

string decodifica(const vector<int>& token, const vector<pair<pair<int,int>, int>>& regole){
    map<int, string> vocabolario;

    for(int i = 0; i < 256; i++){
        vocabolario[i] = string(1, static_cast<char>(i));
    }

    for (const auto& r : regole) {
        vocabolario[r.second] = vocabolario[r.first.first] + vocabolario[r.first.second];
    }

    string testo;
    for (int t : token) {
        testo.append(vocabolario[t]);
    }
    return testo;
}

vector<int> codifica(const string& testo, const vector<pair<pair<int,int>, int>>& regole){
    auto token = aToken(testo);
    for(const auto& r : regole){
        token = unisci(token,r.first, r.second);
    }
    return token;
}