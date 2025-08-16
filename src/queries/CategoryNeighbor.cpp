#include "queries/CategoryNeighbor.hpp"
#include "data/Point.hpp"
#include <limits>
#include <stdexcept>

Point CategoryNeighbor::find(const std::vector<Point>& points, double x, double y, const std::string& category) {
    if (points.empty()) {
        throw std::runtime_error("Lista de pontos vazia");
    }

    Point target(x, y);
    Point nearest;
    double minDist = std::numeric_limits<double>::max();
    bool found = false;

    for (const auto& p : points) {
        if (p.category == category) {
            double dist = p.distanceTo(target);
            if (dist < minDist) {
                minDist = dist;
                nearest = p;
                found = true;
            }
        }
    }

    if (!found) {
        throw std::runtime_error("Nenhum POI encontrado com a categoria: " + category);
    }

    return nearest;
}

Point CategoryNeighbor::findInTree(const SpatialStructure& tree, double x, double y, const std::string& category) {
    Point target(x, y);
    Point nearest;
    double minDist = std::numeric_limits<double>::max();

    // Otimização: busca global com filtro (pode ser melhorado com poda espacial)
    auto allPoints = tree.rangeQuery(-180, -90, 180, 90); // Limites globais
    return find(allPoints, x, y, category);
}