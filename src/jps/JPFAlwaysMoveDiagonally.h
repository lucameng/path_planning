#ifndef JPF_ALWAYS_MOVE_DIAGONALLY_H
#define JPF_ALWAYS_MOVE_DIAGONALLY_H

#include "JumpPointFinderBase.h"

class JPFAlwaysMoveDiagonally : public JumpPointFinderBase {
public:
    JPFAlwaysMoveDiagonally() : JumpPointFinderBase() {}

protected:
    std::pair<int, int> _jump(int x, int y, int px, int py) override;
    std::vector<std::pair<int, int>> _findNeighbors(Node* node) override;
};

#endif // JPF_ALWAYS_MOVE_DIAGONALLY_H
