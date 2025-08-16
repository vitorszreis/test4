#ifndef CSV_EXPORTER_HPP
#define CSV_EXPORTER_HPP

#include <vector>
#include <string>
#include "data/Point.hpp"

class CSVExporter {
public:
    static void exportToCSV(const std::vector<Point>& points, const std::string& filename);
};

#endif // CSV_EXPORTER_HPP