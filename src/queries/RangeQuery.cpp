#include "queries/RangeQuery.hpp"

std::vector<Point> RangeQuery::query(const std::vector<Point>& points, 
                                    double xMin, double yMin, 
                                    double xMax, double yMax) {
    std::vector<Point> results;
    for (const auto& p : points) {
        if (p.x >= xMin && p.x <= xMax && p.y >= yMin && p.y <= yMax) {
            results.push_back(p);
        }
    }
    return results;
}