#ifndef POINT_HPP
#define POINT_HPP

#include <string>
#include <cmath>

class Point {
public:
    double x;           // Longitude (coordenada X)
    double y;           // Latitude (coordenada Y)
    std::string name;   // Nome do POI
    std::string category; // Categoria (ex: "restaurant", "hospital")

    // Construtor
    Point(double x = 0.0, double y = 0.0, const std::string& name = "", const std::string& category = "");

    // Calcula a distância euclidiana entre este ponto e outro
    double distanceTo(const Point& other) const;

    // Sobrecarga do operador == para comparação
    bool operator==(const Point& other) const;
};

#endif // POINT_HPP