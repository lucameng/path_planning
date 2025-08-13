#ifndef BIDIJKSTRAFINDER_H
#define BIDIJKSTRAFINDER_H

#include "BiAStarFinder.h"

class BiDijkstraFinder : public BiAStarFinder {
public:
    BiDijkstraFinder(bool allowDiagonal = false, bool dontCrossCorners = false,
                   DiagonalMovement diagonalMovement = DiagonalMovement::IfAtMostOneObstacle)
        : BiAStarFinder(allowDiagonal, dontCrossCorners, diagonalMovement, 
                      [](Node* a, Node* b) { return 0; }) {
    }
};

#endif // BIDIJKSTRAFINDER_H
