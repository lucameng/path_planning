#ifndef BESTFIRSTFINDER_H
#define BESTFIRSTFINDER_H

#include "AStarFinder.h"

/**
 * Best-First-Search path-finder.
 */
class BestFirstFinder : public AStarFinder {
public:
    BestFirstFinder(bool allowDiagonal = false, bool dontCrossCorners = false,
                    DiagonalMovement diagonalMovement = DiagonalMovement::IfAtMostOneObstacle)
        : AStarFinder(allowDiagonal, dontCrossCorners, diagonalMovement) {
        // 保存原始的启发式函数
        auto orig = this->heuristic;

        // 重写启发式函数，并增加权重
        this->heuristic = [orig](Node* a, Node* b) {
            return orig(a, b) * 1000000.0;
        };
    }
};

#endif // BESTFIRSTFINDER_H
