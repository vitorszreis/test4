#include "data/Point.hpp"
#include <cmath>

Point::Point(double x, double y, const std::string& name, const std::string& category)
    : x(x), y(y), name(name), category(category) {}

double Point::distanceTo(const Point& other) const {
    double dx = x - other.x;
    double dy = y - other.y;
    return std::sqrt(dx * dx + dy * dy);
}

bool Point::operator==(const Point& other) const {
    return (x == other.x) && (y == other.y) && (name == other.name) && (category == other.category);
}