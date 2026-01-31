#include "tests.h"
#include <fstream>
#include <sstream>
#include <chrono>

void readInput(const std::string& filename, std::vector<Record>& data, int n) {
    std::ifstream fin(filename);
    data.clear();
    if (!fin.is_open()) return;

    std::string line;
    int i = 0;
    while (i < n && std::getline(fin, line)) {
        std::stringstream ss(line);
        Record r;
        ss >> r.date;

        r.fio.clear();
        std::string token;
        while (ss >> token) {
            if (!token.empty() && std::isdigit(token[0])) {
                r.key = std::stoi(token);
                break;
            }
            r.fio += token + " ";
        }
        r.index = i;
        r.text.clear();
        std::getline(ss, r.text);
        data.push_back(r);
        ++i;
    }
}

template<typename Clock>
double measureTime(std::function<void()> func) {
    auto start = Clock::now();
    func();
    auto end = Clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

template double measureTime<>(std::function<void()> func);

void writeResults(const std::string& filename, const std::vector<Record>& records, const std::vector<bool>& matches, double time_ms) {
    std::ofstream fout(filename);
    for (size_t i = 0; i < records.size(); ++i) {
        if (matches[i]) {
            fout << records[i].index << "\t"
                << records[i].date << "\t"
                << records[i].fio << "\t"
                << records[i].key << "\t"
                << records[i].text << "\n";
        }
    }
    fout << "Time (ms): " << time_ms << "\n";
}
