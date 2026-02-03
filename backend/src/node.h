#ifndef NODE_H
#define NODE_H

struct Node {
    int x;
    int y;
    bool walkable;
    int g;  // Cost from start
    int h;  // Heuristic cost to end
    int f;  // Total cost (g + h)
    Node* parent;

    Node() : x(0), y(0), walkable(true), g(0), h(0), f(0), parent(nullptr) {}
    Node(int x, int y) : x(x), y(y), walkable(true), g(0), h(0), f(0), parent(nullptr) {}

    bool operator==(const Node& other) const {
        return x == other.x && y == other.y;
    }
};

#endif // NODE_H
