#ifndef ASTARFINDER_H
#define ASTARFINDER_H

#include <functional>
#include <vector>
#include <queue>
#include "Grid.h"
#include "Heuristic.h"
#include "DiagonalMovement.h"
#include "Node.h"

class AStarFinder {
public:
    // 构造函数
    AStarFinder(bool allowDiagonal = false, bool dontCrossCorners = false,
                DiagonalMovement diagonalMovement = DiagonalMovement::IfAtMostOneObstacle,
                std::function<int(Node*, Node*)> heuristic = Heuristic::manhattan, double weight = 1.0);

    // 查找路径
    std::vector<std::pair<int, int>> findPath(int startX, int startY, int endX, int endY, Grid& grid);

private:
    bool allowDiagonal;
    bool dontCrossCorners;
    double weight;
    DiagonalMovement diagonalMovement;

    // 比较函数，用于 priority_queue
    struct NodeCompare {
        bool operator()(Node* a, Node* b) {
            return a->f > b->f;  // 小的f值优先
        }
    };

protected:
    std::function<int(Node*, Node*)> heuristic;
};

#endif // ASTARFINDER_H
