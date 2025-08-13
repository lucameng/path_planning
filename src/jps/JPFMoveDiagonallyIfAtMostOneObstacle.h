#ifndef JPF_MOVE_DIAGONALLY_IF_AT_MOST_ONE_OBSTACLE_H
#define JPF_MOVE_DIAGONALLY_IF_AT_MOST_ONE_OBSTACLE_H

#include "JumpPointFinderBase.h"
#include "DiagonalMovement.h"  // 引入斜对角相关的定义

class JPFMoveDiagonallyIfAtMostOneObstacle : public JumpPointFinderBase {
public:
    JPFMoveDiagonallyIfAtMostOneObstacle() : JumpPointFinderBase() {}

protected:
    std::pair<int, int> _jump(int x, int y, int px, int py) override;
    std::vector<std::pair<int, int>> _findNeighbors(Node* node) override;
};

#endif // JPF_MOVE_DIAGONALLY_IF_AT_MOST_ONE_OBSTACLE_H
