#pragma once
#include "structs.h"
#include <vector>
#include <string>
#include <functional>
#include <chrono>

void readInput(const std::string& filename, std::vector<Record>& data, int n);

template<typename Clock = std::chrono::high_resolution_clock>
double measureTime(std::function<void()> func);

void writeResults(const std::string& filename, const std::vector<Record>& records, const std::vector<bool>& matches, double time_ms);
