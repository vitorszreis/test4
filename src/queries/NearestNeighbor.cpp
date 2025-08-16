#include "queries/NearestNeighbor.hpp"
#include <limits>

Point NearestNeighbor::find(const std::vector<Point>& points, double x, double y) {
    if (points.empty()) throw std::runtime_error("No points provided");

    Point target(x, y);
    Point nearest;
    double minDist = std::numeric_limits<double>::max();

    for (const auto& p : points) {
        double dist = p.distanceTo(target);
        if (dist < minDist) {
            minDist = dist;
            nearest = p;
        }
    }
    return nearest;
}