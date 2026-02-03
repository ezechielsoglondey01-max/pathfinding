#ifndef PATHFINDING_H
#define PATHFINDING_H

#include <vector>
#include <string>
#include "node.h"

struct PathfindingResult {
    std::vector<std::vector<int>> visited;
    std::vector<std::vector<int>> path;
    bool success;
    std::string error;
};

class Pathfinding {
public:
    static PathfindingResult findPath(
        const std::string& algorithm,
        const std::vector<std::vector<int>>& grid,
        const std::vector<int>& start,
        const std::vector<int>& end,
        bool allowDiagonal
    );

private:
    static PathfindingResult aStar(
        const std::vector<std::vector<int>>& grid,
        const std::vector<int>& start,
        const std::vector<int>& end,
        bool allowDiagonal
    );

    static PathfindingResult dijkstra(
        const std::vector<std::vector<int>>& grid,
        const std::vector<int>& start,
        const std::vector<int>& end,
        bool allowDiagonal
    );

    static PathfindingResult bfs(
        const std::vector<std::vector<int>>& grid,
        const std::vector<int>& start,
        const std::vector<int>& end,
        bool allowDiagonal
    );

    static PathfindingResult dfs(
        const std::vector<std::vector<int>>& grid,
        const std::vector<int>& start,
        const std::vector<int>& end,
        bool allowDiagonal
    );

    static PathfindingResult greedy(
        const std::vector<std::vector<int>>& grid,
        const std::vector<int>& start,
        const std::vector<int>& end,
        bool allowDiagonal
    );

    static int heuristic(const Node& a, const Node& b);
    static std::vector<Node> getNeighbors(
        const std::vector<std::vector<int>>& grid,
        const Node& node,
        bool allowDiagonal
    );
    static std::vector<std::vector<int>> reconstructPath(Node* endNode);
};

#endif // PATHFINDING_H
