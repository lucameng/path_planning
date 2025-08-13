#include "JPFMoveDiagonallyIfAtMostOneObstacle.h"

std::pair<int, int> JPFMoveDiagonallyIfAtMostOneObstacle::_jump(int x, int y, int px, int py) {
    if (!grid->isWalkableAt(x, y)) {
        return {-1, -1}; // 如果当前位置不可走，返回无效
    }

    if (trackJumpRecursion) {
        grid->getNodeAt(x, y)->opened = true; // 标记当前节点为已测试
    }

    if (*grid->getNodeAt(x, y) == *endNode) {
        return {x, y}; // 找到目标节点，返回
    }

    // 检查斜对角方向的强制邻居
    int dx = x - px, dy = y - py;
    if (dx != 0 && dy != 0) {
        if ((grid->isWalkableAt(x - dx, y + dy) && !grid->isWalkableAt(x - dx, y)) ||
            (grid->isWalkableAt(x + dx, y - dy) && !grid->isWalkableAt(x, y - dy))) {
            return {x, y};
        }
        // 对角线移动时，必须检查垂直/水平跳跃点
        if (_jump(x + dx, y, x, y) != std::make_pair(-1, -1) ||
            _jump(x, y + dy, x, y) != std::make_pair(-1, -1)) {
            return {x, y};
        }
    }
    // 水平/垂直移动
    else {
        if (dx != 0) { // x轴方向移动
            if ((grid->isWalkableAt(x + dx, y + 1) && !grid->isWalkableAt(x, y + 1)) ||
                (grid->isWalkableAt(x + dx, y - 1) && !grid->isWalkableAt(x, y - 1))) {
                return {x, y};
            }
        } else { // y轴方向移动
            if ((grid->isWalkableAt(x + 1, y + dy) && !grid->isWalkableAt(x + 1, y)) ||
                (grid->isWalkableAt(x - 1, y + dy) && !grid->isWalkableAt(x - 1, y))) {
                return {x, y};
            }
        }
    }

    // 对角线移动时，确保其中一个垂直或水平邻居开放
    if (grid->isWalkableAt(x + dx, y) || grid->isWalkableAt(x, y + dy)) {
        return _jump(x + dx, y + dy, x, y);
    } else {
        return {-1, -1}; // 没有找到有效的跳跃点
    }
}

std::vector<std::pair<int, int>> JPFMoveDiagonallyIfAtMostOneObstacle::_findNeighbors(Node* node) {
    std::vector<std::pair<int, int>> neighbors;
    Node* parent = node->parent;
    int x = node->x, y = node->y;
    int px, py, dx, dy;

    if (parent) {
        px = parent->x;
        py = parent->y;
        // 获取移动的方向
        dx = (x - px) / std::max(std::abs(x - px), 1);
        dy = (y - py) / std::max(std::abs(y - py), 1);

        // 检查斜对角方向
        if (dx != 0 && dy != 0) {
            if (grid->isWalkableAt(x, y + dy)) neighbors.push_back({x, y + dy});
            if (grid->isWalkableAt(x + dx, y)) neighbors.push_back({x + dx, y});
            if (grid->isWalkableAt(x, y + dy) || grid->isWalkableAt(x + dx, y)) {
                neighbors.push_back({x + dx, y + dy});
            }
            if (!grid->isWalkableAt(x - dx, y) && grid->isWalkableAt(x, y + dy)) {
                neighbors.push_back({x - dx, y + dy});
            }
            if (!grid->isWalkableAt(x, y - dy) && grid->isWalkableAt(x + dx, y)) {
                neighbors.push_back({x + dx, y - dy});
            }
        }
        // 检查水平/垂直方向
        else {
            if (dx == 0) {
                if (grid->isWalkableAt(x, y + dy)) {
                    neighbors.push_back({x, y + dy});
                    if (!grid->isWalkableAt(x + 1, y)) neighbors.push_back({x + 1, y + dy});
                    if (!grid->isWalkableAt(x - 1, y)) neighbors.push_back({x - 1, y + dy});
                }
            } else {
                if (grid->isWalkableAt(x + dx, y)) {
                    neighbors.push_back({x + dx, y});
                    if (!grid->isWalkableAt(x, y + 1)) neighbors.push_back({x + dx, y + 1});
                    if (!grid->isWalkableAt(x, y - 1)) neighbors.push_back({x + dx, y - 1});
                }
            }
        }
    } else {
        // 如果没有父节点，返回所有邻居
        auto neighborNodes = grid->getNeighbors(node, DiagonalMovement::IfAtMostOneObstacle);
        for (auto& neighborNode : neighborNodes) {
            neighbors.push_back({neighborNode->x, neighborNode->y});
        }
    }

    return neighbors;
}
