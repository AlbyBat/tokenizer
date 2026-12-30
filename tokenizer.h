#pragma once
#include <map>
#include <string>
#include <utility>
#include <vector>
using namespace std;


using Rule = pair<pair<int,int>, int>;

vector<int> toTokens(const string& text);
map<pair<int,int>, int> countPairs(const vector<int>& tokens);
vector<int> mergePair(const vector<int>& tokens, pair<int,int> tokenPair, int newId);
vector<Rule> train(vector<int> tokens, int numMerges);
string decode(const vector<int>& tokens, const vector<Rule>& rules);
vector<int> encode(const string& text, const vector<Rule>& rules);
string readFile(const string& path);
void saveRules(const string& path, const vector<Rule>& rules);
vector<Rule> loadRules(const string& path);
