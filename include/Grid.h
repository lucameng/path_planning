#ifndef GRID_H
#define GRID_H

#include <vector>
#include <stdexcept>
#include "Node.h"
#include "DiagonalMovement.h"

class Grid {
private:
    std::vector<std::vector<Node*>> nodes;  // 使用普通指针
    int width;
    int height;

public:
    // 构造函数，初始化网格
    Grid(int width, int height) : width(width), height(height) {
        nodes.resize(height);
        for (int i = 0; i < height; ++i) {
            nodes[i].resize(width);
            for (int j = 0; j < width; ++j) {
                nodes[i][j] = new Node(j, i);  // 使用 `new` 创建节点
            }
        }
    }

    // 通过矩阵构造
    Grid(const std::vector<std::vector<int>>& matrix) {
        height = matrix.size();
        width = matrix[0].size();
        nodes.resize(height);
        for (int i = 0; i < height; ++i) {
            nodes[i].resize(width);
            for (int j = 0; j < width; ++j) {
                nodes[i][j] = new Node(j, i);
                if (matrix[i][j] != 0) {
                    nodes[i][j]->walkable = false;  // 非零表示不可走
                }
            }
        }
    }

    // 析构函数，释放所有节点
    ~Grid() {
        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                delete nodes[i][j];  // 手动释放内存
            }
        }
    }

    // 获取指定位置的节点
    Node* getNodeAt(int x, int y) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            return nullptr;  // 如果越界，返回空指针
        }
        return nodes[y][x];
    }

    // 判断节点是否可走
    bool isWalkableAt(int x, int y) {
        return isInside(x, y) && nodes[y][x]->walkable;
    }

    // 判断位置是否在网格内
    bool isInside(int x, int y) {
        return x >= 0 && x < width && y >= 0 && y < height;
    }

    // 设置位置的可走性
    void setWalkableAt(int x, int y, bool walkable) {
        if (isInside(x, y)) {
            nodes[y][x]->walkable = walkable;
        } else {
            throw std::out_of_range("Coordinates are out of range.");
        }
    }

    /**
    * Get the neighbors of the given node.
    *
    *     offsets      diagonalOffsets:
    *  +---+---+---+    +---+---+---+
    *  |   | 0 |   |    | 0 |   | 1 |
    *  +---+---+---+    +---+---+---+
    *  | 3 |   | 1 |    |   |   |   |
    *  +---+---+---+    +---+---+---+
    *  |   | 2 |   |    | 3 |   | 2 |
    *  +---+---+---+    +---+---+---+
    *
    *  When allowDiagonal is true, if offsets[i] is valid, then
    *  diagonalOffsets[i] and
    *  diagonalOffsets[(i + 1) % 4] is valid.
    * @param {Node} node
    * @param {DiagonalMovement} diagonalMovement
    */
    std::vector<Node*> getNeighbors(Node* node, DiagonalMovement diagonalMovement) {
        std::vector<Node*> neighbors;
        int x = node->x, y = node->y;
        bool s0 = false, s1 = false, s2 = false, s3 = false;
        bool d0 = false, d1 = false, d2 = false, d3 = false;

        // 上
        if (isWalkableAt(x, y - 1)) {
            neighbors.push_back(nodes[y - 1][x]);
            s0 = true;
        }
        // 右
        if (isWalkableAt(x + 1, y)) {
            neighbors.push_back(nodes[y][x + 1]);
            s1 = true;
        }
        // 下
        if (isWalkableAt(x, y + 1)) {
            neighbors.push_back(nodes[y + 1][x]);
            s2 = true;
        }
        // 左
        if (isWalkableAt(x - 1, y)) {
            neighbors.push_back(nodes[y][x - 1]);
            s3 = true;
        }

        // 根据对角线策略判断是否允许对角线移动
        if (diagonalMovement == DiagonalMovement::Never) {
            return neighbors;
        }

        if (diagonalMovement == DiagonalMovement::OnlyWhenNoObstacles) {
            d0 = s3 && s0;
            d1 = s0 && s1;
            d2 = s1 && s2;
            d3 = s2 && s3;
        } else if (diagonalMovement == DiagonalMovement::IfAtMostOneObstacle) {
            d0 = s3 || s0;
            d1 = s0 || s1;
            d2 = s1 || s2;
            d3 = s2 || s3;
        } else if (diagonalMovement == DiagonalMovement::Always) {
            d0 = true;
            d1 = true;
            d2 = true;
            d3 = true;
        } else {
            throw std::invalid_argument("Invalid DiagonalMovement option");
        }

        // 对角线
        if (d0 && isWalkableAt(x - 1, y - 1)) {
            neighbors.push_back(nodes[y - 1][x - 1]);
        }
        if (d1 && isWalkableAt(x + 1, y - 1)) {
            neighbors.push_back(nodes[y - 1][x + 1]);
        }
        if (d2 && isWalkableAt(x + 1, y + 1)) {
            neighbors.push_back(nodes[y + 1][x + 1]);
        }
        if (d3 && isWalkableAt(x - 1, y + 1)) {
            neighbors.push_back(nodes[y + 1][x - 1]);
        }

        return neighbors;
    }

    // 克隆网格
    Grid clone() const {
        Grid newGrid(width, height);
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                newGrid.nodes[y][x] = new Node(x, y);
                newGrid.nodes[y][x]->walkable = nodes[y][x]->walkable;
            }
        }
        return newGrid;
    }
};

#endif // GRID_H
