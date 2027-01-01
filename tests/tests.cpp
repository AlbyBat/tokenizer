#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../tokenizer.h"
#include <stdexcept>
#include <string>
#include <fstream>
#include <cstdio>
void writeFile(const std::string& path, const std::string& content){
    std::ofstream file(path);
    if(!file){
        throw std::runtime_error("Couldn't open this file path: " + path);
    }
    file << content;
}

TEST_CASE("toTokens splits text into bytes") {
    CHECK(toTokens("ab") == std::vector<int>{97, 98});
}
TEST_CASE("countPairs counts adjacent pairs") {
    auto counts = countPairs({97, 97, 97, 98});

    CHECK(counts.size() == 2);
    CHECK(counts[{97, 97}] == 2);
    CHECK(counts[{97, 98}] == 1);
}
TEST_CASE("mergePair replaces overlapping pairs from left to right") {
    auto merge = mergePair({97,97,97},{97,97},256);
    CHECK(merge == std::vector<int>{256, 97});
}
TEST_CASE("train learns the merges in order of frequency") {
    auto textTokenized = toTokens("aaabdaaabac");
    auto rules = train(textTokenized,3);
    CHECK(rules == std::vector<Rule>{
        {{97, 97}, 256},
        {{97, 98}, 257},
        {{256, 257}, 258}
    });
}
TEST_CASE("train stops early when no pair appears twice"){
    auto textTokenized = toTokens("abc");
    int numMerges = 3;
    auto rules = train(textTokenized,numMerges);
    CHECK(rules.empty());
}
TEST_CASE("toTokens returns empty token vector on empty input string"){
    CHECK(toTokens("").empty());
}
TEST_CASE("train returns empty rules vector on empty input tokens vector"){
    CHECK(train(std::vector<int>{},5).empty());
}
TEST_CASE("encode returns empty token vector on empty input string"){
    Tokenizer tokenizer({{{97, 97}, 256}});
    CHECK(tokenizer.encode("").empty());
}
TEST_CASE("decode returns empty string on empty input vector"){
    Tokenizer tokenizer({{{97, 97}, 256}});
    CHECK(tokenizer.decode({}).empty());
}
TEST_CASE("encode works fine with just 1 byte input") {
    Tokenizer tokenizer({{{97, 97}, 256}});
    auto result = tokenizer.encode("a");
    CHECK(result == std::vector<int>{97});
}
TEST_CASE("decode works fine with just 1 byte input") {
    Tokenizer tokenizer({{{97, 97}, 256}});
    auto result = tokenizer.decode({97});
    CHECK(result == "a");
}
TEST_CASE("decoding an encoded string that contains 2byte character outputs the same character") {
    Tokenizer tokenizer({{{97, 97}, 256}});
    auto result = tokenizer.decode(tokenizer.encode("\xC3\xA8"));
    CHECK(result == "\xC3\xA8"); // è
    auto encoded = tokenizer.encode("\xC3\xA8");
    CHECK(encoded == std::vector<int>{195, 168});
}
TEST_CASE("Tokenizer rejects rules with a gap in the ids") {
    std::vector<Rule> rules{{{97, 97}, 300}};
    CHECK_THROWS_AS(Tokenizer{rules}, std::runtime_error);
}
TEST_CASE("Tokenizer rejects rules with unclaimed ids") {
    std::vector<Rule> rules{{{97, 256}, 256}};
    CHECK_THROWS_AS(Tokenizer{rules}, std::runtime_error);
}
TEST_CASE("decode rejects inexistent tokens") {
    std::vector<Rule> rules{{{97, 97}, 256}};
    CHECK_THROWS_AS(Tokenizer{rules}.decode(std::vector<int>{999}), std::out_of_range);
}
TEST_CASE("loadRules doesn't load files that dont exist") {
    CHECK_THROWS_AS(loadRules(""), std::runtime_error);
}
TEST_CASE("loadRules rejects non numeric content") {
    std::string path = "testRules.txt";
    writeFile(path,"97 abc 256\n");
    CHECK_THROWS_AS(loadRules(path), std::runtime_error);
    std::remove(path.c_str());
}
TEST_CASE("loadRules rejects a truncated file") {
    std::string path = "testRules.txt";
    writeFile(path,"97 97 256\n97 98");
    CHECK_THROWS_AS(loadRules(path), std::runtime_error);
    std::remove(path.c_str());
}
TEST_CASE("saveRules and loadRules concatenated output the same rules") {
    std::string path = "testRules.txt";
    std::vector<Rule> rules ={{{97, 97}, 256},{{97, 98},257}};
    saveRules(path,rules);
    CHECK(loadRules(path) == rules);
    std::remove(path.c_str());
}
TEST_CASE("loadRules rejects malformed rows in rulesFile") {
    std::string path = "testRules.txt";
    writeFile(path,"97 97 256 5\n");
    CHECK_THROWS_AS(loadRules(path), std::runtime_error);
    std::remove(path.c_str());
}