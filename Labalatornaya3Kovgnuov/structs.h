#pragma once
#include <string>
#include <vector>

struct Record {
    std::string date;
    std::string fio;
    std::string text;
    int key;
    int index;
};

struct ACNode {
    std::vector<int> next;
    int link;
    std::vector<int> output;
};

struct AhoCorasick {
    std::vector<ACNode> trie;
    std::vector<std::string> patterns;
};

struct BM {
    std::string pattern;
    std::vector<int> badChar;
    std::vector<int> goodSuffix;
};
