#ifndef JUMP_POINT_FINDER_H
#define JUMP_POINT_FINDER_H

#include "JumpPointFinderBase.h"
#include "JPFNeverMoveDiagonally.h"
#include "JPFAlwaysMoveDiagonally.h"
#include "JPFMoveDiagonallyIfNoObstacles.h"
#include "JPFMoveDiagonallyIfAtMostOneObstacle.h"

class JumpPointFinder {
public:
    // 工厂方法，根据 DiagonalMovement 类型创建相应的 JumpPointFinderBase 派生类
    static JumpPointFinderBase* create(DiagonalMovement diagonalMovement) {
        switch (diagonalMovement) {
        case DiagonalMovement::Never:
            return new JPFNeverMoveDiagonally();
        case DiagonalMovement::Always:
            return new JPFAlwaysMoveDiagonally();
        case DiagonalMovement::OnlyWhenNoObstacles:
            return new JPFMoveDiagonallyIfNoObstacles();
        case DiagonalMovement::IfAtMostOneObstacle:
            return new JPFMoveDiagonallyIfAtMostOneObstacle();
        default:
            return nullptr;  // 如果传入的值没有匹配的选项，则返回 nullptr
        }
    }
};

#endif // JUMP_POINT_FINDER_H
