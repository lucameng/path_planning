#include "JumpPointFinderBase.h"
#include <algorithm>

JumpPointFinderBase::JumpPointFinderBase(bool trackRecursion)
    : trackJumpRecursion(trackRecursion),
      openList([](Node* nodeA, Node* nodeB) { return nodeA->f > nodeB->f; }) {}

std::vector<Node*> JumpPointFinderBase::findPath(int startX, int startY, int endX, int endY, Grid* grid) {
    this->grid = grid;
    startNode = grid->getNodeAt(startX, startY);
    endNode = grid->getNodeAt(endX, endY);

    startNode->g = startNode->f = 0;
    openList.push(startNode);
    startNode->opened = true;

    while (!openList.empty()) {
        Node* node = openList.top();
        openList.pop();
        node->closed = true;

        if (node == endNode) {
            std::vector<Node*> path;
            for (Node* n = endNode; n != nullptr; n = n->parent) {
                path.push_back(n);
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        _identifySuccessors(node);
    }

    return {}; // No path found
}

void JumpPointFinderBase::_identifySuccessors(Node* node) {
    auto neighbors = _findNeighbors(node);
    for (auto& neighbor : neighbors) {
        auto jumpPoint = _jump(neighbor.first, neighbor.second, node->x, node->y);
        if (jumpPoint != std::make_pair(-1, -1)) {
            Node* jumpNode = grid->getNodeAt(jumpPoint.first, jumpPoint.second);
            if (jumpNode->closed) continue;

            double d = std::sqrt(std::pow(jumpNode->x - node->x, 2) + std::pow(jumpNode->y - node->y, 2));
            double ng = node->g + d;

            if (!jumpNode->opened || ng < jumpNode->g) {
                jumpNode->g = ng;
                jumpNode->h = std::abs(jumpNode->x - endNode->x) + std::abs(jumpNode->y - endNode->y);
                jumpNode->f = jumpNode->g + jumpNode->h;
                jumpNode->parent = node;

                if (!jumpNode->opened) {
                    openList.push(jumpNode);
                    jumpNode->opened = true;
                }
            }
        }
    }
}
