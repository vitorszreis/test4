#ifndef CATEGORY_QUERY_HPP
#define CATEGORY_QUERY_HPP

#include "data/Point.hpp"
#include <vector>
#include <string>

class CategoryQuery {
public:
    static std::vector<Point> filterByCategory(const std::vector<Point>& points, const std::string& category);
};

#endif // CATEGORY_QUERY_HPP