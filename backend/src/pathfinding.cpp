#include "pathfinding.h"
#include <algorithm>
#include <cmath>
#include <queue>
#include <unordered_set>
#include <unordered_map>
#include <limits>

// Hash function for Node to use in unordered_set/unordered_map
struct NodeHash {
    std::size_t operator()(const Node& node) const {
        return std::hash<int>()(node.x) ^ (std::hash<int>()(node.y) << 1);
    }
};

struct NodeEqual {
    bool operator()(const Node& a, const Node& b) const {
        return a.x == b.x && a.y == b.y;
    }
};

int Pathfinding::heuristic(const Node& a, const Node& b) {
    // Manhattan distance
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

std::vector<Node> Pathfinding::getNeighbors(
    const std::vector<std::vector<int>>& grid,
    const Node& node,
    bool allowDiagonal
) {
    std::vector<Node> neighbors;
    int rows = grid.size();
    int cols = grid[0].size();

    // Cardinal directions
    int dx[] = {0, 1, 0, -1};
    int dy[] = {-1, 0, 1, 0};

    // Diagonal directions
    int dxDiag[] = {-1, -1, 1, 1};
    int dyDiag[] = {-1, 1, -1, 1};

    // Check cardinal neighbors
    for (int i = 0; i < 4; i++) {
        int newX = node.x + dx[i];
        int newY = node.y + dy[i];

        if (newX >= 0 && newX < rows && newY >= 0 && newY < cols) {
            if (grid[newX][newY] == 0) {  // 0 means walkable
                neighbors.push_back(Node(newX, newY));
            }
        }
    }

    // Check diagonal neighbors if allowed
    if (allowDiagonal) {
        for (int i = 0; i < 4; i++) {
            int newX = node.x + dxDiag[i];
            int newY = node.y + dyDiag[i];

            if (newX >= 0 && newX < rows && newY >= 0 && newY < cols) {
                if (grid[newX][newY] == 0) {
                    neighbors.push_back(Node(newX, newY));
                }
            }
        }
    }

    return neighbors;
}

std::vector<std::vector<int>> Pathfinding::reconstructPath(Node* endNode) {
    std::vector<std::vector<int>> path;
    Node* current = endNode;

    while (current != nullptr) {
        path.push_back({current->x, current->y});
        current = current->parent;
    }

    std::reverse(path.begin(), path.end());
    
    // Remove start and end nodes as per frontend requirement
    if (path.size() > 2) {
        path.erase(path.begin());  // Remove start
        path.pop_back();           // Remove end
    } else {
        path.clear();  // If path is just start->end, return empty
    }
    
    return path;
}

PathfindingResult Pathfinding::aStar(
    const std::vector<std::vector<int>>& grid,
    const std::vector<int>& start,
    const std::vector<int>& end,
    bool allowDiagonal
) {
    PathfindingResult result;
    result.success = false;

    int rows = grid.size();
    int cols = grid[0].size();

    if (start[0] < 0 || start[0] >= rows || start[1] < 0 || start[1] >= cols ||
        end[0] < 0 || end[0] >= rows || end[1] < 0 || end[1] >= cols) {
        result.error = "Invalid start or end coordinates";
        return result;
    }

    if (grid[start[0]][start[1]] == 1 || grid[end[0]][end[1]] == 1) {
        result.error = "Start or end node is a wall";
        return result;
    }

    Node startNode(start[0], start[1]);
    Node endNode(end[0], end[1]);

    // Priority queue for open set (min-heap based on f value)
    auto compare = [](const Node* a, const Node* b) {
        return a->f > b->f;
    };
    std::priority_queue<Node*, std::vector<Node*>, decltype(compare)> openSet(compare);

    // Maps to store nodes
    std::unordered_map<int, Node*> allNodes;  // Key: x * cols + y
    std::unordered_set<int, std::hash<int>> closedSet;

    startNode.g = 0;
    startNode.h = heuristic(startNode, endNode);
    startNode.f = startNode.g + startNode.h;

    int startKey = startNode.x * cols + startNode.y;
    allNodes[startKey] = new Node(startNode);
    openSet.push(allNodes[startKey]);

    while (!openSet.empty()) {
        Node* current = openSet.top();
        openSet.pop();

        int currentKey = current->x * cols + current->y;
        if (closedSet.find(currentKey) != closedSet.end()) {
            continue;
        }

        closedSet.insert(currentKey);
        result.visited.push_back({current->x, current->y});

        if (current->x == endNode.x && current->y == endNode.y) {
            result.path = reconstructPath(current);
            result.success = true;
            break;
        }

        std::vector<Node> neighbors = getNeighbors(grid, *current, allowDiagonal);
        for (const Node& neighbor : neighbors) {
            int neighborKey = neighbor.x * cols + neighbor.y;

            if (closedSet.find(neighborKey) != closedSet.end()) {
                continue;
            }

            int tentativeG = current->g + 1;
            if (allowDiagonal && 
                std::abs(neighbor.x - current->x) == 1 && 
                std::abs(neighbor.y - current->y) == 1) {
                tentativeG = current->g + 1;  // Diagonal cost (can be sqrt(2) for more accuracy)
            }

            Node* neighborNode;
            if (allNodes.find(neighborKey) == allNodes.end()) {
                neighborNode = new Node(neighbor);
                allNodes[neighborKey] = neighborNode;
            } else {
                neighborNode = allNodes[neighborKey];
            }

            if (tentativeG < neighborNode->g || neighborNode->g == 0) {
                neighborNode->parent = current;
                neighborNode->g = tentativeG;
                neighborNode->h = heuristic(*neighborNode, endNode);
                neighborNode->f = neighborNode->g + neighborNode->h;
                openSet.push(neighborNode);
            }
        }
    }

    // Clean up allocated nodes
    for (auto& pair : allNodes) {
        delete pair.second;
    }

    if (!result.success) {
        result.error = "No path found";
    }

    return result;
}

PathfindingResult Pathfinding::dijkstra(
    const std::vector<std::vector<int>>& grid,
    const std::vector<int>& start,
    const std::vector<int>& end,
    bool allowDiagonal
) {
    PathfindingResult result;
    result.success = false;

    int rows = grid.size();
    int cols = grid[0].size();

    if (start[0] < 0 || start[0] >= rows || start[1] < 0 || start[1] >= cols ||
        end[0] < 0 || end[0] >= rows || end[1] < 0 || end[1] >= cols) {
        result.error = "Invalid start or end coordinates";
        return result;
    }

    if (grid[start[0]][start[1]] == 1 || grid[end[0]][end[1]] == 1) {
        result.error = "Start or end node is a wall";
        return result;
    }

    Node startNode(start[0], start[1]);
    Node endNode(end[0], end[1]);

    // Priority queue for open set (min-heap based on g value)
    auto compare = [](const Node* a, const Node* b) {
        return a->g > b->g;
    };
    std::priority_queue<Node*, std::vector<Node*>, decltype(compare)> openSet(compare);

    // Maps to store nodes
    std::unordered_map<int, Node*> allNodes;
    std::unordered_set<int, std::hash<int>> closedSet;

    startNode.g = 0;
    int startKey = startNode.x * cols + startNode.y;
    allNodes[startKey] = new Node(startNode);
    openSet.push(allNodes[startKey]);

    while (!openSet.empty()) {
        Node* current = openSet.top();
        openSet.pop();

        int currentKey = current->x * cols + current->y;
        if (closedSet.find(currentKey) != closedSet.end()) {
            continue;
        }

        closedSet.insert(currentKey);
        result.visited.push_back({current->x, current->y});

        if (current->x == endNode.x && current->y == endNode.y) {
            result.path = reconstructPath(current);
            result.success = true;
            break;
        }

        std::vector<Node> neighbors = getNeighbors(grid, *current, allowDiagonal);
        for (const Node& neighbor : neighbors) {
            int neighborKey = neighbor.x * cols + neighbor.y;

            if (closedSet.find(neighborKey) != closedSet.end()) {
                continue;
            }

            int tentativeG = current->g + 1;

            Node* neighborNode;
            if (allNodes.find(neighborKey) == allNodes.end()) {
                neighborNode = new Node(neighbor);
                neighborNode->g = std::numeric_limits<int>::max();
                allNodes[neighborKey] = neighborNode;
            } else {
                neighborNode = allNodes[neighborKey];
            }

            if (tentativeG < neighborNode->g) {
                neighborNode->parent = current;
                neighborNode->g = tentativeG;
                openSet.push(neighborNode);
            }
        }
    }

    // Clean up allocated nodes
    for (auto& pair : allNodes) {
        delete pair.second;
    }

    if (!result.success) {
        result.error = "No path found";
    }

    return result;
}

PathfindingResult Pathfinding::bfs(
    const std::vector<std::vector<int>>& grid,
    const std::vector<int>& start,
    const std::vector<int>& end,
    bool allowDiagonal
) {
    PathfindingResult result;
    result.success = false;

    int rows = grid.size();
    int cols = grid[0].size();

    if (start[0] < 0 || start[0] >= rows || start[1] < 0 || start[1] >= cols ||
        end[0] < 0 || end[0] >= rows || end[1] < 0 || end[1] >= cols) {
        result.error = "Invalid start or end coordinates";
        return result;
    }

    if (grid[start[0]][start[1]] == 1 || grid[end[0]][end[1]] == 1) {
        result.error = "Start or end node is a wall";
        return result;
    }

    Node startNode(start[0], start[1]);
    Node endNode(end[0], end[1]);

    std::queue<Node*> openSet;
    std::unordered_map<int, Node*> allNodes;
    std::unordered_set<int, std::hash<int>> visited;

    int startKey = startNode.x * cols + startNode.y;
    allNodes[startKey] = new Node(startNode);
    openSet.push(allNodes[startKey]);
    visited.insert(startKey);

    while (!openSet.empty()) {
        Node* current = openSet.front();
        openSet.pop();

        result.visited.push_back({current->x, current->y});

        if (current->x == endNode.x && current->y == endNode.y) {
            result.path = reconstructPath(current);
            result.success = true;
            break;
        }

        std::vector<Node> neighbors = getNeighbors(grid, *current, allowDiagonal);
        for (const Node& neighbor : neighbors) {
            int neighborKey = neighbor.x * cols + neighbor.y;

            if (visited.find(neighborKey) != visited.end()) {
                continue;
            }

            visited.insert(neighborKey);
            Node* neighborNode = new Node(neighbor);
            neighborNode->parent = current;
            allNodes[neighborKey] = neighborNode;
            openSet.push(neighborNode);
        }
    }

    // Clean up allocated nodes
    for (auto& pair : allNodes) {
        delete pair.second;
    }

    if (!result.success) {
        result.error = "No path found";
    }

    return result;
}

PathfindingResult Pathfinding::dfs(
    const std::vector<std::vector<int>>& grid,
    const std::vector<int>& start,
    const std::vector<int>& end,
    bool allowDiagonal
) {
    PathfindingResult result;
    result.success = false;

    int rows = grid.size();
    int cols = grid[0].size();

    if (start[0] < 0 || start[0] >= rows || start[1] < 0 || start[1] >= cols ||
        end[0] < 0 || end[0] >= rows || end[1] < 0 || end[1] >= cols) {
        result.error = "Invalid start or end coordinates";
        return result;
    }

    if (grid[start[0]][start[1]] == 1 || grid[end[0]][end[1]] == 1) {
        result.error = "Start or end node is a wall";
        return result;
    }

    Node startNode(start[0], start[1]);
    Node endNode(end[0], end[1]);

    // Stack for DFS (LIFO)
    std::vector<Node*> openSet;
    std::unordered_map<int, Node*> allNodes;
    std::unordered_set<int, std::hash<int>> visited;

    int startKey = startNode.x * cols + startNode.y;
    allNodes[startKey] = new Node(startNode);
    openSet.push_back(allNodes[startKey]);
    visited.insert(startKey);

    while (!openSet.empty()) {
        Node* current = openSet.back();
        openSet.pop_back();

        result.visited.push_back({current->x, current->y});

        if (current->x == endNode.x && current->y == endNode.y) {
            result.path = reconstructPath(current);
            result.success = true;
            break;
        }

        std::vector<Node> neighbors = getNeighbors(grid, *current, allowDiagonal);
        for (const Node& neighbor : neighbors) {
            int neighborKey = neighbor.x * cols + neighbor.y;

            if (visited.find(neighborKey) != visited.end()) {
                continue;
            }

            visited.insert(neighborKey);
            Node* neighborNode = new Node(neighbor);
            neighborNode->parent = current;
            allNodes[neighborKey] = neighborNode;
            openSet.push_back(neighborNode);
        }
    }

    // Clean up allocated nodes
    for (auto& pair : allNodes) {
        delete pair.second;
    }

    if (!result.success) {
        result.error = "No path found";
    }

    return result;
}

PathfindingResult Pathfinding::greedy(
    const std::vector<std::vector<int>>& grid,
    const std::vector<int>& start,
    const std::vector<int>& end,
    bool allowDiagonal
) {
    PathfindingResult result;
    result.success = false;

    int rows = grid.size();
    int cols = grid[0].size();

    if (start[0] < 0 || start[0] >= rows || start[1] < 0 || start[1] >= cols ||
        end[0] < 0 || end[0] >= rows || end[1] < 0 || end[1] >= cols) {
        result.error = "Invalid start or end coordinates";
        return result;
    }

    if (grid[start[0]][start[1]] == 1 || grid[end[0]][end[1]] == 1) {
        result.error = "Start or end node is a wall";
        return result;
    }

    Node startNode(start[0], start[1]);
    Node endNode(end[0], end[1]);

    // Priority queue for open set (min-heap based on h value only - greedy)
    auto compare = [](const Node* a, const Node* b) {
        return a->h > b->h;
    };
    std::priority_queue<Node*, std::vector<Node*>, decltype(compare)> openSet(compare);

    // Maps to store nodes
    std::unordered_map<int, Node*> allNodes;
    std::unordered_set<int, std::hash<int>> closedSet;

    startNode.h = heuristic(startNode, endNode);

    int startKey = startNode.x * cols + startNode.y;
    allNodes[startKey] = new Node(startNode);
    openSet.push(allNodes[startKey]);

    while (!openSet.empty()) {
        Node* current = openSet.top();
        openSet.pop();

        int currentKey = current->x * cols + current->y;
        if (closedSet.find(currentKey) != closedSet.end()) {
            continue;
        }

        closedSet.insert(currentKey);
        result.visited.push_back({current->x, current->y});

        if (current->x == endNode.x && current->y == endNode.y) {
            result.path = reconstructPath(current);
            result.success = true;
            break;
        }

        std::vector<Node> neighbors = getNeighbors(grid, *current, allowDiagonal);
        for (const Node& neighbor : neighbors) {
            int neighborKey = neighbor.x * cols + neighbor.y;

            if (closedSet.find(neighborKey) != closedSet.end()) {
                continue;
            }

            Node* neighborNode;
            if (allNodes.find(neighborKey) == allNodes.end()) {
                neighborNode = new Node(neighbor);
                neighborNode->parent = current;
                neighborNode->h = heuristic(*neighborNode, endNode);
                allNodes[neighborKey] = neighborNode;
                openSet.push(neighborNode);
            }
        }
    }

    // Clean up allocated nodes
    for (auto& pair : allNodes) {
        delete pair.second;
    }

    if (!result.success) {
        result.error = "No path found";
    }

    return result;
}

PathfindingResult Pathfinding::findPath(
    const std::string& algorithm,
    const std::vector<std::vector<int>>& grid,
    const std::vector<int>& start,
    const std::vector<int>& end,
    bool allowDiagonal
) {
    if (algorithm == "A_STAR") {
        return aStar(grid, start, end, allowDiagonal);
    } else if (algorithm == "DIJKSTRA") {
        return dijkstra(grid, start, end, allowDiagonal);
    } else if (algorithm == "BFS") {
        return bfs(grid, start, end, allowDiagonal);
    } else if (algorithm == "DFS") {
        return dfs(grid, start, end, allowDiagonal);
    } else if (algorithm == "GREEDY") {
        return greedy(grid, start, end, allowDiagonal);
    } else {
        PathfindingResult result;
        result.success = false;
        result.error = "Unknown algorithm: " + algorithm;
        return result;
    }
}
