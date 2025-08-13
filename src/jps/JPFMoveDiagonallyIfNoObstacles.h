#ifndef JPF_MOVE_DIAGONALLY_IF_NO_OBSTACLES_H
#define JPF_MOVE_DIAGONALLY_IF_NO_OBSTACLES_H

#include "JumpPointFinderBase.h"

class JPFMoveDiagonallyIfNoObstacles : public JumpPointFinderBase {
public:
    JPFMoveDiagonallyIfNoObstacles() : JumpPointFinderBase() {}

protected:
    std::pair<int, int> _jump(int x, int y, int px, int py) override;
    std::vector<std::pair<int, int>> _findNeighbors(Node* node) override;
};

#endif // JPF_MOVE_DIAGONALLY_IF_NO_OBSTACLES_H
