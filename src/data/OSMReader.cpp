#include "data/OSMReader.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

std::vector<Point> OSMReader::readCSV(const std::string& filename) {
    std::vector<Point> points;
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Falha ao abrir arquivo: " + filename);
    }

    std::string line;
    std::getline(file, line); // Pula cabeçalho

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string lonStr, latStr, name, category;
        
        std::getline(ss, lonStr, ',');
        std::getline(ss, latStr, ',');
        std::getline(ss, name, ',');
        std::getline(ss, category, ',');

        try {
            double lon = std::stod(lonStr);
            double lat = std::stod(latStr);
            points.emplace_back(lon, lat, name, category);
        } catch (...) {
            continue; // Ignora linhas inválidas
        }
    }

    return points;
}