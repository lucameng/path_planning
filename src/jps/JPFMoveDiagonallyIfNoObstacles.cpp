#include "JPFMoveDiagonallyIfNoObstacles.h"

std::pair<int, int> JPFMoveDiagonallyIfNoObstacles::_jump(int x, int y, int px, int py) {
    if (!grid->isWalkableAt(x, y)) return {-1, -1};

    if (trackJumpRecursion) grid->getNodeAt(x, y)->opened = true;

    if (*grid->getNodeAt(x, y) == *endNode) return {x, y};

    int dx = x - px, dy = y - py;

    if (dx != 0 && dy != 0) {
        if (_jump(x + dx, y, x, y) != std::make_pair(-1, -1) || _jump(x, y + dy, x, y) != std::make_pair(-1, -1)) {
            return {x, y};
        }
    } else {
        if (dx != 0) {
            if ((grid->isWalkableAt(x, y - 1) && !grid->isWalkableAt(x - dx, y - 1)) ||
                (grid->isWalkableAt(x, y + 1) && !grid->isWalkableAt(x - dx, y + 1))) {
                return {x, y};
            }
        } else if (dy != 0) {
            if ((grid->isWalkableAt(x - 1, y) && !grid->isWalkableAt(x - 1, y - dy)) ||
                (grid->isWalkableAt(x + 1, y) && !grid->isWalkableAt(x + 1, y - dy))) {
                return {x, y};
            }
        }
    }

    return _jump(x + dx, y + dy, x, y);
}

std::vector<std::pair<int, int>> JPFMoveDiagonallyIfNoObstacles::_findNeighbors(Node* node) {
    std::vector<std::pair<int, int>> neighbors;
    Node* parent = node->parent;
    int x = node->x, y = node->y;
    int px, py, dx, dy;

    // 如果节点有父节点，则执行有方向的剪枝，否则返回所有邻居
    if (parent) {
        px = parent->x;
        py = parent->y;

        // 计算当前节点到父节点的方向
        dx = (x - px) / std::max(std::abs(x - px), 1);
        dy = (y - py) / std::max(std::abs(y - py), 1);

        // 对角线剪枝（只有在没有障碍的情况下才允许对角线）
        if (dx != 0 && dy != 0) {
            // 检查对角线邻居，确保没有障碍
            if (grid->isWalkableAt(x, y + dy) && grid->isWalkableAt(x + dx, y)) {
                neighbors.push_back({x + dx, y + dy});
            }
        }

        // 水平或垂直剪枝
        else if (dx != 0) {
            if (grid->isWalkableAt(x, y + dy)) {
                neighbors.push_back({x, y + dy});
            }
            if (grid->isWalkableAt(x + dx, y)) {
                neighbors.push_back({x + dx, y});
            }
        } 
        else if (dy != 0) {
            if (grid->isWalkableAt(x + dx, y)) {
                neighbors.push_back({x + dx, y});
            }
            if (grid->isWalkableAt(x, y + dy)) {
                neighbors.push_back({x, y + dy});
            }
        }
    } 
    // 如果没有父节点，返回所有邻居
    else {
        auto neighborNodes = grid->getNeighbors(node, DiagonalMovement::OnlyWhenNoObstacles);
        for (const auto& neighborNode : neighborNodes) {
            neighbors.push_back({neighborNode->x, neighborNode->y});
        }
    }

    return neighbors;
}