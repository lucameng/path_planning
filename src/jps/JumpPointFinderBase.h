#ifndef JUMP_POINT_FINDER_BASE_H
#define JUMP_POINT_FINDER_BASE_H

#include <vector>
#include <queue>
#include <cmath>
#include <functional>
#include <unordered_map>
#include "Grid.h"

class JumpPointFinderBase {
protected:
    Grid* grid;
    Node* startNode;
    Node* endNode;
    std::priority_queue<Node*, std::vector<Node*>, std::function<bool(Node*, Node*)>> openList;
    bool trackJumpRecursion;

public:
    JumpPointFinderBase(bool trackRecursion = false);
    virtual ~JumpPointFinderBase() = default;

    std::vector<Node*> findPath(int startX, int startY, int endX, int endY, Grid* grid);

protected:
    virtual void _identifySuccessors(Node* node);
    virtual std::vector<std::pair<int, int>> _findNeighbors(Node* node) = 0;
    virtual std::pair<int, int> _jump(int x, int y, int px, int py) = 0;
};

#endif // JUMP_POINT_FINDER_BASE_H
