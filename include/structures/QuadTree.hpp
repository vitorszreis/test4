#ifndef QUADTREE_HPP
#define QUADTREE_HPP

#include <vector>
#include <memory>
#include <limits>
#include "data/Point.hpp"

#include "SpatialStructure.hpp"


class QuadTree : public SpatialStructure {

private:
    struct BoundingBox {
        double xMin, yMin, xMax, yMax;
        bool contains(double x, double y) const;
        bool intersects(double x1, double y1, double x2, double y2) const;
    };

    struct Node {
        static const int CAPACITY = 4;
        BoundingBox boundary;
        std::vector<Point> points;
        std::unique_ptr<Node> nw, ne, sw, se; // Sub-quadrantes

        Node(double xMin, double yMin, double xMax, double yMax);
        bool insert(Point p);
    };

    std::unique_ptr<Node> root;

    void subdivide(Node* node);
    void rangeQueryRec(Node* node, double xMin, double yMin, double xMax, double yMax, std::vector<Point>& results) const;
    void nearestNeighborRec(Node* node, const Point& target, Point& best, double& bestDist) const;

    mutable size_t comparisonCount; // Contador de comparações


public:
    QuadTree(double xMin, double yMin, double xMax, double yMax);
    void insert(Point p);
    std::vector<Point> rangeQuery(double xMin, double yMin, double xMax, double yMax) const;
    Point nearestNeighbor(double x, double y) const;
    Point nearestNeighborWithCategory(double x, double y, const std::string& category) const;

    size_t getComparisonCount() const { return comparisonCount; }
    void resetComparisonCount() { comparisonCount = 0; }
};

#endif 