#ifndef IDASTARFINDER_H
#define IDASTARFINDER_H

#include <functional>
#include <vector>
#include "Grid.h"
#include "Heuristic.h"
#include "DiagonalMovement.h"
#include "Node.h"

class IDAStarFinder {
public:
    // 构造函数
    IDAStarFinder(bool allowDiagonal = false, bool dontCrossCorners = false,
                  DiagonalMovement diagonalMovement = DiagonalMovement::IfAtMostOneObstacle,
                  std::function<int(Node*, Node*)> heuristic = Heuristic::manhattan, double weight = 1.0, 
                  bool trackRecursion = false, double timeLimit = std::numeric_limits<double>::infinity());

    // 查找路径
    std::vector<std::pair<int, int>> findPath(int startX, int startY, int endX, int endY, Grid& grid);

private:
    bool allowDiagonal;
    bool dontCrossCorners;
    DiagonalMovement diagonalMovement;
    std::function<int(Node*, Node*)> heuristic;
    double weight;
    bool trackRecursion;
    double timeLimit;

    // 节点递归搜索
    double search(Node* node, double g, double cutoff, std::vector<std::pair<int, int>>& route, int depth, Grid& grid);

    // 比较函数，用于 priority_queue
    struct NodeCompare {
        bool operator()(Node* a, Node* b) {
            return a->f > b->f;  // 小的f值优先
        }
    };
};

#endif // IDASTARFINDER_H
