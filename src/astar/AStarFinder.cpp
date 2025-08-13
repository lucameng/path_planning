#include "AStarFinder.h"
#include <cmath>
#include <algorithm>

AStarFinder::AStarFinder(bool allowDiagonal, bool dontCrossCorners,
                         DiagonalMovement diagonalMovement, 
                         std::function<int(Node*, Node*)> heuristic, double weight)
    : allowDiagonal(allowDiagonal), dontCrossCorners(dontCrossCorners),
      diagonalMovement(diagonalMovement), heuristic(heuristic), weight(weight) {}

std::vector<std::pair<int, int>> AStarFinder::findPath(int startX, int startY, int endX, int endY, Grid& grid) {
    // 创建优先队列，按照 f 值排序
    std::priority_queue<Node*, std::vector<Node*>, NodeCompare> openList;

    Node* startNode = grid.getNodeAt(startX, startY);
    Node* endNode = grid.getNodeAt(endX, endY);

    startNode->g = 0;
    startNode->f = 0;

    openList.push(startNode);
    startNode->opened = true;

    while (!openList.empty()) {
        Node* currentNode = openList.top();
        openList.pop();
        currentNode->closed = true;

        if (currentNode == endNode) {
            // 生成路径
            std::vector<std::pair<int, int>> path;
            Node* node = endNode;
            while (node != nullptr) {
                path.push_back({node->x, node->y});
                node = node->parent;
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        // 获取邻居节点
        std::vector<Node*> neighbors = grid.getNeighbors(currentNode, diagonalMovement);
        for (Node* neighbor : neighbors) {
            if (neighbor->closed) continue;

            int tentativeG = currentNode->g + (currentNode->x == neighbor->x || currentNode->y == neighbor->y ? 1 : std::sqrt(2));

            if (!neighbor->opened || tentativeG < neighbor->g) {
                neighbor->g = tentativeG;
                neighbor->h = heuristic(neighbor, endNode) * weight;
                neighbor->f = neighbor->g + neighbor->h;
                neighbor->parent = currentNode;

                if (!neighbor->opened) {
                    openList.push(neighbor);
                    neighbor->opened = true;
                } else {
                    // 如果更新了 f 值，重新加入队列
                    openList.push(neighbor);
                }
            }
        }
    }

    return {};  // 如果没有路径
}
