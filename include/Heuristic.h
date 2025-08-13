#ifndef HERURISTIC_H
#define HERURISTIC_H

#include <cmath>
#include <algorithm>
#include "Node.h"


namespace Heuristic {

    /**
        * Manhattan distance.
        * @param dx - Difference in x.
        * @param dy - Difference in y.
        * @return dx + dy
        */

    inline int manhattan(Node* a, Node* b) {
        return std::abs(a->x - b->x) + std::abs(a->y - b->y);
    }

    /**
        * Euclidean distance.
        * @param dx - Difference in x.
        * @param dy - Difference in y.
        * @return sqrt(dx * dx + dy * dy)
        */
    inline double euclidean(Node* a, Node* b) {
        int dx = a->x - b->x;
        int dy = a->y - b->y;
        return std::sqrt(dx * dx + dy * dy);
    }

    /**
        * Octile distance.
        * @param dx - Difference in x.
        * @param dy - Difference in y.
        * @return sqrt(dx * dx + dy * dy) for grids
        */
    inline int octile(Node* a, Node* b) {
        int dx = std::abs(a->x - b->x);
        int dy = std::abs(a->y - b->y);
        return std::min(dx, dy) * std::sqrt(2) + std::abs(dx - dy);
    }

    /**
        * Chebyshev distance.
        * @param dx - Difference in x.
        * @param dy - Difference in y.
        * @return max(dx, dy)
        */
    inline int chebyshev(Node* a, Node* b) {
        int dx = std::abs(a->x - b->x);
        int dy = std::abs(a->y - b->y);
        return std::max(dx, dy);
    }

} // namespace Heuristic


#endif // HERURISTIC_H