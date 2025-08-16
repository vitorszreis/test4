#include "data/CSVExporter.hpp"
#include <fstream>

void CSVExporter::exportToCSV(const std::vector<Point>& points, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + filename);
    }

    file << "longitude,latitude,name,category\n";
    for (const auto& p : points) {
        file << p.x << "," << p.y << ",\"" << p.name << "\"," << p.category << "\n";
    }
}