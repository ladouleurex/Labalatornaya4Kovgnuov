#include "structs.h"
#include "search.h"
#include "tests.h"
#include <vector>
#include <string>
#include <iostream>

int main() {
    std::vector<Record> data;
    int n = 10000;
    readInput("input10000.txt", data, n);

    std::string bmPattern = "R";
    int minBM = 2;

    std::vector<std::string> acPatterns = { "D", "J", "M", "R"};
    int minAC = 2;

    std::vector<bool> bmMatches(data.size(), false);
    BM bm;
    bmInit(bm, bmPattern);
    bmBuild(bm);

    double bmTime = measureTime([&] {
        for (size_t i = 0; i < data.size(); ++i) {
            int countFIO = countBM(data[i].fio, bm);
            int countText = countBM(data[i].text, bm);
            int total = countFIO + countText;
            bmMatches[i] = (total == minBM);
        }
        });
    writeResults("output_bm.txt", data, bmMatches, bmTime);

    std::vector<bool> acMatches(data.size(), false);
    AhoCorasick ac;
    acInit(ac);
    for (const auto& p : acPatterns) acAddPattern(ac, p);
    acBuild(ac);

    double acTime = measureTime([&] {
        for (size_t i = 0; i < data.size(); ++i) {
            int total = acCount(ac, data[i].fio, data[i].text);
            acMatches[i] = (total == minAC);
        }
        });
    writeResults("output_aho.txt", data, acMatches, acTime);

    std::cout << "BM time: " << bmTime << " ms\n";
    std::cout << "AC time: " << acTime << " ms\n";

    return 0;
}
