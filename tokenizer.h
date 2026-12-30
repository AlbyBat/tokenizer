#pragma once
#include <map>
#include <string>
#include <utility>
#include <vector>
#include <cstdint>
#include <unordered_map>


using Rule = std::pair<std::pair<int,int>, int>;

class Tokenizer {
public:
    explicit Tokenizer(const std::vector<Rule>& rules);
    std::vector<int> encode(const std::string& text) const;
    std::string decode(const std::vector<int>& tokens) const;
private:
    std::vector<Rule> rules_;
    std::vector<std::string> vocab_;
    std::unordered_map<std::uint64_t, int> merges_;
};



std::vector<int> toTokens(const std::string& text);
std::map<std::pair<int,int>, int> countPairs(const std::vector<int>& tokens);
std::vector<int> mergePair(const std::vector<int>& tokens, std::pair<int,int> tokenPair, int newId);
std::vector<Rule> train(std::vector<int> tokens, int numMerges);
std::string decode(const std::vector<int>& tokens, const std::vector<Rule>& rules);
std::vector<int> encode(const std::string& text, const std::vector<Rule>& rules);
std::string readFile(const std::string& path);
void saveRules(const std::string& path, const std::vector<Rule>& rules);
std::vector<Rule> loadRules(const std::string& path);

static std::uint64_t key(int a, int b);