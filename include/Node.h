#ifndef NODE_H
#define NODE_H

class Node {
public:
    int x, y;        // The coordinates of the node
    bool walkable;   // Whether the node is walkable

    // A* algorithm attributes
    int g, h, f;     // A*, f = g + h
    Node* parent;    // Parent node
    bool opened;     // Whether the node is in the open list
    bool closed;     // Whether the node is in the closed list

    // Constructor with default values for g, h, f, opened, and closed
    Node(int x, int y, bool walkable = true)
        : x(x), y(y), walkable(walkable), g(0), h(0), f(0), parent(nullptr), opened(false), closed(false) {}

    // Overloaded equality operator to compare nodes
    bool operator==(const Node& other) const {
        return x == other.x && y == other.y;
    }
};

#endif // NODE_H
