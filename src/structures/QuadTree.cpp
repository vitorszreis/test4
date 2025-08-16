#include "structures/QuadTree.hpp"
#include <algorithm>
#include <limits>

// --- BoundingBox ---
bool QuadTree::BoundingBox::contains(double x, double y) const {
    return (x >= xMin && x <= xMax && y >= yMin && y <= yMax);
}

bool QuadTree::BoundingBox::intersects(double x1, double y1, double x2, double y2) const {
    return !(x1 > xMax || x2 < xMin || y1 > yMax || y2 < yMin);
}

// --- Node ---
QuadTree::Node::Node(double xMin, double yMin, double xMax, double yMax) 
    : boundary{xMin, yMin, xMax, yMax}, nw(nullptr), ne(nullptr), sw(nullptr), se(nullptr) {}

bool QuadTree::Node::insert(Point p) {
    if (!boundary.contains(p.x, p.y)) return false;

    if (points.size() < CAPACITY) {
        points.push_back(p);
        return true;
    }

    if (!nw) subdivide(this);
    if (nw->insert(p)) return true;
    if (ne->insert(p)) return true;
    if (sw->insert(p)) return true;
    if (se->insert(p)) return true;

    return false;
}

// --- QuadTree ---
QuadTree::QuadTree(double xMin, double yMin, double xMax, double yMax) 
    : root(std::make_unique<Node>(xMin, yMin, xMax, yMax)), comparisonCount(0) {}

void QuadTree::subdivide(Node* node) {
    double xMid = (node->boundary.xMin + node->boundary.xMax) / 2;
    double yMid = (node->boundary.yMin + node->boundary.yMax) / 2;

    node->nw = std::make_unique<Node>(node->boundary.xMin, yMid, xMid, node->boundary.yMax);
    node->ne = std::make_unique<Node>(xMid, yMid, node->boundary.xMax, node->boundary.yMax);
    node->sw = std::make_unique<Node>(node->boundary.xMin, node->boundary.yMin, xMid, yMid);
    node->se = std::make_unique<Node>(xMid, node->boundary.yMin, node->boundary.xMax, yMid);
}

void QuadTree::insert(Point p) {
    comparisonCount++; // Conta cada tentativa de inserção
    if (!root->insert(p)) {
        throw std::runtime_error("Point outside QuadTree bounds");
    }
}

std::vector<Point> QuadTree::rangeQuery(double xMin, double yMin, double xMax, double yMax) const {
    comparisonCount = 0; // Reseta o contador
    std::vector<Point> results;
    rangeQueryRec(root.get(), xMin, yMin, xMax, yMax, results);
    return results;
}

void QuadTree::rangeQueryRec(Node* node, double xMin, double yMin, double xMax, double yMax, std::vector<Point>& results) const {
    if (!node) return;

    if (!node->boundary.intersects(xMin, yMin, xMax, yMax)) return;

    for (const auto& p : node->points) {
        comparisonCount++; // Conta cada verificação de ponto
        if (p.x >= xMin && p.x <= xMax && p.y >= yMin && p.y <= yMax) {
            results.push_back(p);
        }
    }

    rangeQueryRec(node->nw.get(), xMin, yMin, xMax, yMax, results);
    rangeQueryRec(node->ne.get(), xMin, yMin, xMax, yMax, results);
    rangeQueryRec(node->sw.get(), xMin, yMin, xMax, yMax, results);
    rangeQueryRec(node->se.get(), xMin, yMin, xMax, yMax, results);
}

Point QuadTree::nearestNeighbor(double x, double y) const {
    if (!root) throw std::runtime_error("QuadTree is empty");
    comparisonCount = 0; // Reseta o contador
    Point target(x, y);
    Point best;
    double bestDist = std::numeric_limits<double>::max();
    nearestNeighborRec(root.get(), target, best, bestDist);
    return best;
}

void QuadTree::nearestNeighborRec(Node* node, const Point& target, Point& best, double& bestDist) const {
    if (!node) return;
    comparisonCount++; // Conta cada chamada recursiva

    for (const auto& p : node->points) {
        comparisonCount++; // Conta cada cálculo de distância
        double dist = p.distanceTo(target);
        if (dist < bestDist) {
            bestDist = dist;
            best = p;
        }
    }

    auto checkChild = [&](const std::unique_ptr<Node>& child) {
        if (child && child->boundary.contains(target.x, target.y)) {
            nearestNeighborRec(child.get(), target, best, bestDist);
        }
    };

    checkChild(node->nw);
    checkChild(node->ne);
    checkChild(node->sw);
    checkChild(node->se);
}

Point QuadTree::nearestNeighborWithCategory(double x, double y, const std::string& category) const {
    comparisonCount = 0; // Reseta o contador
    auto points = rangeQuery(-180, -90, 180, 90); // Busca global
    Point target(x, y);
    Point best;
    double bestDist = std::numeric_limits<double>::max();

    for (const auto& p : points) {
        comparisonCount++; // Conta cada comparação de categoria
        if (p.category == category) {
            double dist = p.distanceTo(target);
            if (dist < bestDist) {
                bestDist = dist;
                best = p;
            }
        }
    }

    if (bestDist == std::numeric_limits<double>::max()) {
        throw std::runtime_error("No POI found with category: " + category);
    }
    return best;
}
}