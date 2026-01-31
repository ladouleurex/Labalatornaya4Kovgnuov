#pragma once
#include "structs.h"
#include <string>
#include <vector>

void acInit(AhoCorasick& ac);
void acAddPattern(AhoCorasick& ac, const std::string& pattern);
void acBuild(AhoCorasick& ac);
int acCount(const AhoCorasick& ac, const std::string& fio, const std::string& text);

void bmInit(BM& bm, const std::string& pattern);
void bmBuild(BM& bm);
int countBM(const std::string& text, const BM& bm);
