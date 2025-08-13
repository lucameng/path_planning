#ifndef DIJKSTRAFINDER_H
#define DIJKSTRAFINDER_H

#include "AStarFinder.h"

class DijkstraFinder : public AStarFinder {
public:
    DijkstraFinder(bool allowDiagonal = false, bool dontCrossCorners = false,
                   DiagonalMovement diagonalMovement = DiagonalMovement::IfAtMostOneObstacle)
        : AStarFinder(allowDiagonal, dontCrossCorners, diagonalMovement, 
                      [](Node* a, Node* b) { return 0; }) {
    }
};

#endif // DIJKSTRAFINDER_H
