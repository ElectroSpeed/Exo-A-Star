#pragma once
#include <vector>

struct Node {
    int x, y;
    int gCost;
    int hCost;
    int fCost() const { return gCost + hCost; }

    Node* parent;
    bool walkable;
};

class AStar {
public:
    AStar(int width, int height);

    void AddObstacle(int x, int y);
    Node* GetNode(int x, int y);

    std::vector<Node*> FindPath(int startX, int startY, int endX, int endY);

    int width, height;

private:
    std::vector<Node> grid;

    int Heuristic(Node* a, Node* b);
    std::vector<Node*> GetNeighbors(Node* node);
};
