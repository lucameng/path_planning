#include "JPFNeverMoveDiagonally.h"

std::pair<int, int> JPFNeverMoveDiagonally::_jump(int x, int y, int px, int py) {
    if (!grid->isWalkableAt(x, y)) return {-1, -1};

    if (trackJumpRecursion) grid->getNodeAt(x, y)->opened = true;

    if (*grid->getNodeAt(x, y) == *endNode) return {x, y};

    int dx = x - px, dy = y - py;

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
    } else {
        throw std::logic_error("Only horizontal and vertical movements are allowed");
    }

    return _jump(x + dx, y + dy, x, y);
}

std::vector<std::pair<int, int>> JPFNeverMoveDiagonally::_findNeighbors(Node* node) {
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

        // 只允许水平或垂直的邻居
        if (dx != 0) {
            // 水平邻居
            if (grid->isWalkableAt(x, y - 1)) {
                neighbors.push_back({x, y - 1});
            }
            if (grid->isWalkableAt(x, y + 1)) {
                neighbors.push_back({x, y + 1});
            }

            // 检查是否存在横向的障碍物，如果有，则添加相邻的垂直邻居
            if (grid->isWalkableAt(x + dx, y)) {
                neighbors.push_back({x + dx, y});
            }
        } 
        else if (dy != 0) {
            // 垂直邻居
            if (grid->isWalkableAt(x - 1, y)) {
                neighbors.push_back({x - 1, y});
            }
            if (grid->isWalkableAt(x + 1, y)) {
                neighbors.push_back({x + 1, y});
            }

            // 检查是否存在纵向的障碍物，如果有，则添加相邻的水平邻居
            if (grid->isWalkableAt(x, y + dy)) {
                neighbors.push_back({x, y + dy});
            }
        }
    } 
    // 如果没有父节点，返回所有邻居
    else {
        auto neighborNodes = grid->getNeighbors(node, DiagonalMovement::Never);
        for (const auto& neighborNode : neighborNodes) {
            neighbors.push_back({neighborNode->x, neighborNode->y});
        }
    }

    return neighbors;
}