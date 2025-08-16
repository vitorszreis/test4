#ifndef STATISTICS_HPP
#define STATISTICS_HPP

#include <vector>

class Statistics {
public:
    static double mean(const std::vector<double>& values);
    static double median(std::vector<double> values);
};

#endif // STATISTICS_HPP