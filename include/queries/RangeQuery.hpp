#ifndef RANGE_QUERY_HPP
#define RANGE_QUERY_HPP

#include "data/Point.hpp"
#include <vector>

class RangeQuery {
public:
    static std::vector<Point> query(const std::vector<Point>& points, 
                                   double xMin, double yMin, 
                                   double xMax, double yMax);
};

#endif // RANGE_QUERY_HPP