#ifndef UTILS_H
#define UTILS_H

#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>
#include "Node.h"
#include "Grid.h"

namespace Utils {

// Helper function to calculate the Euclidean distance between two coordinates
double euclideanDistance(int x0, int y0, int x1, int y1) {
    return std::sqrt(std::pow(x1 - x0, 2) + std::pow(y1 - y0, 2));
}

// Backtrace the path from the node to the start node
std::vector<std::pair<int, int>> backtrace(Node* node) {
    std::vector<std::pair<int, int>> path;
    while (node != nullptr) {
        path.push_back({node->x, node->y});
        node = node->parent;
    }
    std::reverse(path.begin(), path.end());
    return path;
}

// Bi-directional backtrace
std::vector<std::pair<int, int>> biBacktrace(Node* nodeA, Node* nodeB) {
    auto pathA = backtrace(nodeA);
    auto pathB = backtrace(nodeB);
    pathB.pop_back();  // To avoid duplication of the meeting node
    pathA.insert(pathA.end(), pathB.rbegin(), pathB.rend());
    return pathA;
}

// Calculate the length of the path
double pathLength(const std::vector<std::pair<int, int>>& path) {
    double sum = 0;
    for (size_t i = 1; i < path.size(); ++i) {
        int dx = path[i].first - path[i - 1].first;
        int dy = path[i].second - path[i - 1].second;
        sum += std::sqrt(dx * dx + dy * dy);
    }
    return sum;
}

// Bresenham's line algorithm to get coordinates on a straight line between two points
std::vector<std::pair<int, int>> interpolate(int x0, int y0, int x1, int y1) {
    std::vector<std::pair<int, int>> line;
    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        line.push_back({x0, y0});
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
    return line;
}

// Expand a path with interpolation between each pair of points
std::vector<std::pair<int, int>> expandPath(const std::vector<std::pair<int, int>>& path) {
    std::vector<std::pair<int, int>> expanded;
    for (size_t i = 0; i < path.size() - 1; ++i) {
        auto interpolated = interpolate(path[i].first, path[i].second, path[i + 1].first, path[i + 1].second);
        expanded.insert(expanded.end(), interpolated.begin(), interpolated.end() - 1);
    }
    expanded.push_back(path.back());
    return expanded;
}

// Smoothen the path by checking whether intermediate points are walkable
std::vector<std::pair<int, int>> smoothenPath(Grid& grid, const std::vector<std::pair<int, int>>& path) {
    std::vector<std::pair<int, int>> newPath;
    newPath.push_back(path[0]);

    for (size_t i = 2; i < path.size(); ++i) {
        int sx = path[i - 2].first, sy = path[i - 2].second;
        int ex = path[i].first, ey = path[i].second;

        auto line = interpolate(sx, sy, ex, ey);
        bool blocked = false;

        for (size_t j = 1; j < line.size(); ++j) {
            auto testCoord = line[j];
            if (!grid.isWalkableAt(testCoord.first, testCoord.second)) {
                blocked = true;
                break;
            }
        }

        if (blocked) {
            newPath.push_back(path[i - 1]);
        }
    }
    newPath.push_back(path.back());
    return newPath;
}

// Compress a path by removing redundant points
std::vector<std::pair<int, int>> compressPath(const std::vector<std::pair<int, int>>& path) {
    if (path.size() < 3) return path;

    std::vector<std::pair<int, int>> compressed;
    int sx = path[0].first, sy = path[0].second;
    int px = path[1].first, py = path[1].second;
    int dx = px - sx, dy = py - sy;

    double sq = std::sqrt(dx * dx + dy * dy);
    dx /= sq;
    dy /= sq;

    compressed.push_back({sx, sy});

    for (size_t i = 2; i < path.size(); ++i) {
        int lx = px, ly = py;
        int ldx = dx, ldy = dy;

        px = path[i].first;
        py = path[i].second;

        dx = px - lx;
        dy = py - ly;

        sq = std::sqrt(dx * dx + dy * dy);
        dx /= sq;
        dy /= sq;

        if (dx != ldx || dy != ldy) {
            compressed.push_back({lx, ly});
        }
    }
    compressed.push_back({px, py});
    return compressed;
}
} // namespace Utils

#endif // UTILS_H