#ifndef SPATIAL_STRUCTURE_HPP
#define SPATIAL_STRUCTURE_HPP

#include <vector>
#include "data/Point.hpp"

// Interface base para estruturas espaciais
class SpatialStructure {
public:
    virtual ~SpatialStructure() = default;

    // Insere um ponto na estrutura
    virtual void insert(const Point& p) = 0;

    // Consulta por região retangular
    virtual std::vector<Point> rangeQuery(
        double xMin, double yMin, 
        double xMax, double yMax
    ) const = 0;

    // Busca o vizinho mais próximo
    virtual Point nearestNeighbor(double x, double y) const = 0;

    // Busca o vizinho mais próximo com filtro de categoria
    virtual Point nearestNeighborWithCategory(
        double x, double y, 
        const std::string& category
    ) const = 0;

    // Retorna o número de pontos na estrutura
    virtual size_t size() const = 0;

    // Reinicia contadores de desempenho (opcional)
    virtual void resetComparisonCount() {}

    // Obtém contadores de desempenho (opcional)
    virtual size_t getComparisonCount() const { return 0; }
};

#endif // SPATIAL_STRUCTURE_HPP