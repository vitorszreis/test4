#ifndef NEAREST_NEIGHBOR_HPP
#define NEAREST_NEIGHBOR_HPP

#include "data/Point.hpp"

class NearestNeighbor {
public:
    static Point find(const std::vector<Point>& points, double x, double y);
};

#endif // NEAREST_NEIGHBOR_HPP