#include "structures/KDTree.hpp"

#include <algorithm>
#include <limits>

// --- Métodos Privados ---
std::unique_ptr<KDTree::Node> KDTree::insertRec(std::unique_ptr<Node> node, Point& p, int depth) {
    if (!node) {
        return std::make_unique<Node>(p);
    }

    int axis = depth % 2;
    bool goLeft = (axis == 0) ? (p.x < node->point.x) : (p.y < node->point.y);
    comparisonCount++; // Conta cada comparação de inserção

    if (goLeft) {
        node->left = insertRec(std::move(node->left), p, depth + 1);
    } else {
        node->right = insertRec(std::move(node->right), p, depth + 1);
    }

    return node;
}

void KDTree::rangeQueryRec(Node* node, double xMin, double yMin, double xMax, double yMax, int depth, std::vector<Point>& results) {
    if (!node) return;

    const Point& p = node->point;
    comparisonCount++; // Conta cada verificação de ponto na região
    if (p.x >= xMin && p.x <= xMax && p.y >= yMin && p.y <= yMax) {
        results.push_back(p);
    }

    int axis = depth % 2;
    if (axis == 0) {
        if (node->point.x >= xMin) {
            rangeQueryRec(node->left.get(), xMin, yMin, xMax, yMax, depth + 1, results);
        }
        if (node->point.x <= xMax) {
            rangeQueryRec(node->right.get(), xMin, yMin, xMax, yMax, depth + 1, results);
        }
    } else {
        if (node->point.y >= yMin) {
            rangeQueryRec(node->left.get(), xMin, yMin, xMax, yMax, depth + 1, results);
        }
        if (node->point.y <= yMax) {
            rangeQueryRec(node->right.get(), xMin, yMin, xMax, yMax, depth + 1, results);
        }
    }
}

void KDTree::nearestNeighborRec(Node* node, const Point& target, int depth, Point& best, double& bestDist) {
    if (!node) return;
    comparisonCount++; // Conta cada chamada recursiva

    double currentDist = node->point.distanceTo(target);
    if (currentDist < bestDist) {
        bestDist = currentDist;
        best = node->point;
    }

    int axis = depth % 2;
    bool goLeft = (axis == 0) ? (target.x < node->point.x) : (target.y < node->point.y);

    if (goLeft) {
        nearestNeighborRec(node->left.get(), target, depth + 1, best, bestDist);
        if ((axis == 0 && (target.x + bestDist) >= node->point.x) ||
            (axis == 1 && (target.y + bestDist) >= node->point.y)) {
            nearestNeighborRec(node->right.get(), target, depth + 1, best, bestDist);
        }
    } else {
        nearestNeighborRec(node->right.get(), target, depth + 1, best, bestDist);
        if ((axis == 0 && (target.x - bestDist) <= node->point.x) ||
            (axis == 1 && (target.y - bestDist) <= node->point.y)) {
            nearestNeighborRec(node->left.get(), target, depth + 1, best, bestDist);
        }
    }
}

// --- Métodos Públicos ---
KDTree::KDTree() : root(nullptr), size(0), comparisonCount(0) {}

void KDTree::insert(Point p) {
    root = insertRec(std::move(root), p, 0);
    size++;
}

std::vector<Point> KDTree::rangeQuery(double xMin, double yMin, double xMax, double yMax) {
    comparisonCount = 0; // Reseta o contador antes da consulta
    std::vector<Point> results;
    rangeQueryRec(root.get(), xMin, yMin, xMax, yMax, 0, results);
    return results;
}

Point KDTree::nearestNeighbor(double x, double y) {
    if (!root) throw std::runtime_error("KDTree is empty");
    comparisonCount = 0; // Reseta o contador
    Point target(x, y);
    Point best = root->point;
    double bestDist = best.distanceTo(target);
    nearestNeighborRec(root.get(), target, 0, best, bestDist);
    return best;
}

Point KDTree::nearestNeighborWithCategory(double x, double y, const std::string& category) {
    if (!root) throw std::runtime_error("KDTree is empty");
    comparisonCount = 0; // Reseta o contador
    Point target(x, y);
    Point best;
    double bestDist = std::numeric_limits<double>::max();
    std::vector<Point> allPoints;
    rangeQueryRec(root.get(), -180, -90, 180, 90, 0, allPoints); // Busca global
    
    for (const auto& p : allPoints) {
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