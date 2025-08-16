#ifndef KDTREE_HPP
#define KDTREE_HPP
#include "SpatialStructure.hpp"



#include <vector>
#include <memory>
#include "data/Point.hpp"

class KDTree : public SpatialStructure {
private:
    struct Node {
        Point point;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        Node(Point p) : point(p), left(nullptr), right(nullptr) {}
    };

    std::unique_ptr<Node> root;
    size_t size;

    // Métodos auxiliares
    std::unique_ptr<Node> insertRec(std::unique_ptr<Node> node, Point& p, int depth);
    void rangeQueryRec(Node* node, double xMin, double yMin, double xMax, double yMax, int depth, std::vector<Point>& results);
    void nearestNeighborRec(Node* node, const Point& target, int depth, Point& best, double& bestDist);
    
    mutable size_t comparisonCount; // Contador de comparações

public:
    KDTree() : root(nullptr), size(0) {}

    void insert(Point p);
    std::vector<Point> rangeQuery(double xMin, double yMin, double xMax, double yMax);
    Point nearestNeighbor(double x, double y);
    Point nearestNeighborWithCategory(double x, double y, const std::string& category);

    size_t getSize() const { return size; }

    size_t getComparisonCount() const { return comparisonCount; }
    void resetComparisonCount() { comparisonCount = 0; }
};

#endif // KDTREE_HPP