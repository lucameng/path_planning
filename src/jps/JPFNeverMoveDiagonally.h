#ifndef JPF_NEVER_MOVE_DIAGONALLY_H
#define JPF_NEVER_MOVE_DIAGONALLY_H

#include "JumpPointFinderBase.h"

class JPFNeverMoveDiagonally : public JumpPointFinderBase {
public:
    JPFNeverMoveDiagonally() : JumpPointFinderBase() {}

protected:
    std::pair<int, int> _jump(int x, int y, int px, int py) override;
    std::vector<std::pair<int, int>> _findNeighbors(Node* node) override;
};

#endif // JPF_NEVER_MOVE_DIAGONALLY_H
