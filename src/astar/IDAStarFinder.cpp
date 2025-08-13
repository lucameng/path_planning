#include "IDAStarFinder.h"
#include <cmath>
#include <limits>
#include <algorithm>
#include <chrono>

IDAStarFinder::IDAStarFinder(bool allowDiagonal, bool dontCrossCorners,
                             DiagonalMovement diagonalMovement, std::function<int(Node*, Node*)> heuristic,
                             double weight, bool trackRecursion, double timeLimit)
    : allowDiagonal(allowDiagonal), dontCrossCorners(dontCrossCorners), 
      diagonalMovement(diagonalMovement), heuristic(heuristic), weight(weight),
      trackRecursion(trackRecursion), timeLimit(timeLimit) {}

std::vector<std::pair<int, int>> IDAStarFinder::findPath(int startX, int startY, int endX, int endY, Grid& grid) {
    Node* startNode = grid.getNodeAt(startX, startY);
    Node* endNode = grid.getNodeAt(endX, endY);

    // 计算启发式值
    double cutoff = heuristic(startNode, endNode) * weight;

    // 存储路径
    std::vector<std::pair<int, int>> route;

    // 用于存储搜索的返回值
    double t;
    int depth = 0;
    
    // 迭代直到找到路径或超过最大递归深度
    while (true) {
        t = search(startNode, 0, cutoff, route, depth, grid);

        if (t == std::numeric_limits<double>::infinity()) {
            // 没找到路径
            return {};
        }

        if (t == 0) {
            // 找到了路径
            std::reverse(route.begin(), route.end());  // 反向路径
            return route;
        }

        // 增加深度重新搜索
        cutoff = t;
    }
}

double IDAStarFinder::search(Node* node, double g, double cutoff, std::vector<std::pair<int, int>>& route, int depth, Grid& grid) {
    // 超过时间限制
    if (timeLimit > 0 && (std::chrono::high_resolution_clock::now().time_since_epoch().count() / 1e9) > timeLimit) {
        return std::numeric_limits<double>::infinity();
    }

    double f = g + heuristic(node, grid.getNodeAt(route.back().first, route.back().second)) * weight;

    if (f > cutoff) {
        return f;  // 剪枝
    }

    if (node == grid.getNodeAt(route.back().first, route.back().second)) {
        route.push_back({node->x, node->y});
        return 0;
    }

    double min = std::numeric_limits<double>::infinity();

    std::vector<Node*> neighbors = grid.getNeighbors(node, diagonalMovement);
    for (Node* neighbor : neighbors) {
        // 执行递归查找
        double t = search(neighbor, g + (neighbor->x == node->x || neighbor->y == node->y ? 1 : std::sqrt(2)), cutoff, route, depth + 1, grid);
        
        if (t == 0) {
            route.push_back({node->x, node->y});
            return 0;
        }

        if (t < min) {
            min = t;
        }
    }

    return min;
}
