#include <iostream>
#include <vector>
#include "Grid.h"
#include "Node.h"
#include "JumpPointFinderBase.h"
#include "JPFNeverMoveDiagonally.h"
#include "JPFAlwaysMoveDiagonally.h"
#include "JPFMoveDiagonallyIfNoObstacles.h"

// 简单的测试辅助函数：输出路径
void printPath(const std::vector<std::pair<int, int>>& path) {
    for (const auto& p : path) {
        std::cout << "(" << p.first << ", " << p.second << ") ";
    }
    std::cout << std::endl;
}

void printPath(const std::vector<Node*>& path) {
    for (const auto& node : path) {
        std::cout << "(" << node->x << ", " << node->y << ") ";
    }
    std::cout << std::endl;
}

int main() {
    // 创建一个 5x5 的网格
    Grid grid(5, 5);

    // 设置障碍物，设定一个简单的障碍路径
    // grid.setWalkableAt(2, 1, false);
    // grid.setWalkableAt(2, 2, false);
    // grid.setWalkableAt(2, 3, false);

    // 定义起点和终点
    int startX = 0, startY = 0;
    int endX = 4, endY = 4;

    JPFNeverMoveDiagonally jps_orth;

    std::vector<Node*> path = jps_orth.findPath(startX, startY, endX, endY, &grid);

    if (!path.empty()) {
        std::cout << "Found path: ";
        printPath(path);
    } else {
        std::cout << "No path found!" << std::endl;
    }


    
    JPFMoveDiagonallyIfNoObstacles jps_diag;

    std::vector<Node*> path2 = jps_diag.findPath(startX, startY, endX, endY, &grid);

    if (!path.empty()) {
        std::cout << "Found path: ";
        printPath(path);
    } else {
        std::cout << "No path found!" << std::endl;
    }


    return 0;
}
