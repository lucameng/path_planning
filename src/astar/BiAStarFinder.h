#ifndef BIASTARFINDER_H
#define BIASTARFINDER_H

#include <vector>
#include <queue>
#include <functional>
#include "Grid.h"
#include "Heuristic.h"
#include "DiagonalMovement.h"
#include "Node.h"
#include "Utils.h"

class BiAStarFinder {
public:
    // 构造函数
    BiAStarFinder(bool allowDiagonal = false, bool dontCrossCorners = false,
                  DiagonalMovement diagonalMovement = DiagonalMovement::IfAtMostOneObstacle,
                  std::function<int(Node*, Node*)> heuristic = Heuristic::manhattan, double weight = 1.0);

    // 查找路径
    std::vector<std::pair<int, int>> findPath(int startX, int startY, int endX, int endY, Grid& grid);

private:
    bool allowDiagonal;
    bool dontCrossCorners;
    std::function<int(Node*, Node*)> heuristic;
    double weight;
    DiagonalMovement diagonalMovement;

    struct NodeCompare {
        bool operator()(Node* a, Node* b);
    };
};

#endif // BIASTARFINDER_H
