#include "utils/Statistics.hpp"
#include <algorithm>
#include <numeric>
#include <cmath>

double Statistics::mean(const std::vector<double>& values) {
    if (values.empty()) return 0.0;
    return std::accumulate(values.begin(), values.end(), 0.0) / values.size();
}

double Statistics::median(std::vector<double> values) {
    if (values.empty()) return 0.0;
    std::sort(values.begin(), values.end());
    size_t mid = values.size() / 2;
    return (values.size() % 2 == 0) ? (values[mid] + values[mid - 1]) / 2 : values[mid];
}