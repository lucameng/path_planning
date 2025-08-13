#ifndef DIAGONAL_MOVEMENT_H
#define DIAGONAL_MOVEMENT_H

enum class DiagonalMovement {
    Never,                  // 不允许对角线移动
    Always,                 // 始终允许对角线移动
    OnlyWhenNoObstacles,    // 只有在没有障碍物的情况下允许对角线移动
    IfAtMostOneObstacle     // 只有当最多有一个障碍物时，才允许对角线移动
};

#endif // DIAGONAL_MOVEMENT_H
