#ifndef OSMREADER_HPP
#define OSMREADER_HPP

#include <vector>
#include <string>
#include "data/Point.hpp"

class OSMReader {
public:
    static std::vector<Point> readCSV(const std::string& filename);
};

#endif // OSMREADER_HPP