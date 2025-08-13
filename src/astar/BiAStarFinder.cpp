#include "BiAStarFinder.h"

// 构造函数，初始化启发式函数和其它参数
BiAStarFinder::BiAStarFinder(bool allowDiagonal, bool dontCrossCorners,
                             DiagonalMovement diagonalMovement,
                             std::function<int(Node*, Node*)> heuristic,
                             double weight)
    : allowDiagonal(allowDiagonal), dontCrossCorners(dontCrossCorners), 
      diagonalMovement(diagonalMovement), heuristic(heuristic), weight(weight) {}

// 节点比较函数，用于 priority_queue
bool BiAStarFinder::NodeCompare::operator()(Node* a, Node* b) {
    return a->f > b->f;  // 优先队列按照 f 值排序，f 小的优先
}

// 查找路径的函数
std::vector<std::pair<int, int>> BiAStarFinder::findPath(int startX, int startY, int endX, int endY, Grid& grid) {
    // 创建两个优先队列分别对应起点和终点
    std::priority_queue<Node*, std::vector<Node*>, NodeCompare> startOpenList;
    std::priority_queue<Node*, std::vector<Node*>, NodeCompare> endOpenList;

    Node* startNode = grid.getNodeAt(startX, startY);
    Node* endNode = grid.getNodeAt(endX, endY);
    
    // 设置起点和终点的 f 和 g 值
    startNode->g = 0;
    startNode->f = 0;
    startOpenList.push(startNode);

    endNode->g = 0;
    endNode->f = 0;
    endOpenList.push(endNode);

    startNode->opened = 1; // 标记起点
    endNode->opened = 2;   // 标记终点

    std::vector<std::pair<int, int>> path;
    int BY_START = 1, BY_END = 2;
    int SQRT2 = std::sqrt(2);

    while (!startOpenList.empty() && !endOpenList.empty()) {
        // 从起点队列中取出 f 值最小的节点
        Node* node = startOpenList.top();
        startOpenList.pop();
        node->closed = true;

        std::vector<Node*> neighbors = grid.getNeighbors(node, diagonalMovement);
        for (auto& neighbor : neighbors) {
            if (neighbor->closed) continue;
            if (neighbor->opened == BY_END) {
                return Utils::biBacktrace(node, neighbor);
            }

            int ng = node->g + ((neighbor->x == node->x || neighbor->y == node->y) ? 1 : SQRT2);
            if (neighbor->opened == 0 || ng < neighbor->g) {
                neighbor->g = ng;
                neighbor->h = heuristic(neighbor, endNode);
                neighbor->f = neighbor->g + neighbor->h;
                neighbor->parent = node;

                if (neighbor->opened == 0) {
                    startOpenList.push(neighbor);
                    neighbor->opened = BY_START;
                } else {
                    startOpenList.push(neighbor);
                }
            }
        }

        // 从终点队列中取出 f 值最小的节点
        node = endOpenList.top();
        endOpenList.pop();
        node->closed = true;

        neighbors = grid.getNeighbors(node, diagonalMovement);
        for (auto& neighbor : neighbors) {
            if (neighbor->closed) continue;
            if (neighbor->opened == BY_START) {
                return Utils::biBacktrace(neighbor, node);
            }

            int ng = node->g + ((neighbor->x == node->x || neighbor->y == node->y) ? 1 : SQRT2);
            if (neighbor->opened == 0 || ng < neighbor->g) {
                neighbor->g = ng;
                neighbor->h = heuristic(neighbor, startNode);
                neighbor->f = neighbor->g + neighbor->h;
                neighbor->parent = node;

                if (neighbor->opened == 0) {
                    endOpenList.push(neighbor);
                    neighbor->opened = BY_END;
                } else {
                    endOpenList.push(neighbor);
                }
            }
        }
    }

    // 如果无法找到路径，返回空路径
    return path;
}
