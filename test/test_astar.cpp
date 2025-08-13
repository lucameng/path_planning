#include "AStarFinder.h"
#include "Grid.h"
#include "Heuristic.h"
#include "DiagonalMovement.h"
#include <iostream>

int main() {
    // 创建一个 10x10 的网格
    Grid grid(10, 10);

    // 使用欧几里得距离作为启发式函数，并设置权重
    AStarFinder finder(true, false, DiagonalMovement::IfAtMostOneObstacle, Heuristic::euclidean, 1.0);

    // 查找从 (0, 0) 到 (9, 9) 的路径
    std::vector<std::pair<int, int>> path = finder.findPath(0, 0, 9, 9, grid);

    // 输出路径
    for (const auto& p : path) {
        std::cout << "(" << p.first << ", " << p.second << ")" << std::endl;
    }

    return 0;
}
