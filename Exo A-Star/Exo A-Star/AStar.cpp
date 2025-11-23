#include "AStar.h"
#include <algorithm>
#include <cmath>

AStar::AStar(int width, int height) : width(width), height(height) {
    grid.resize(width * height);

    // Initialize all nodes
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Node& n = grid[y * width + x];
            n.x = x;
            n.y = y;
            n.gCost = 0;
            n.hCost = 0;
            n.parent = nullptr;
            n.walkable = true;
        }
    }
}

void AStar::AddObstacle(int x, int y) {
    GetNode(x, y)->walkable = false;
}

Node* AStar::GetNode(int x, int y) {
    return &grid[y * width + x];
}

int AStar::Heuristic(Node* a, Node* b) {
    // Octile distance (8-direction movement)
    int dx = abs(a->x - b->x);
    int dy = abs(a->y - b->y);
    return 10 * (dx + dy) - 6 * std::min(dx, dy);
}

std::vector<Node*> AStar::GetNeighbors(Node* node) {
    std::vector<Node*> list;

    int dirs[8][2] = {
        { 1, 0 },{-1, 0},{ 0, 1},{ 0,-1 },
        { 1, 1 },{ 1,-1 },{-1, 1 },{-1,-1 }
    };

    for (auto& d : dirs) {
        int nx = node->x + d[0];
        int ny = node->y + d[1];

        if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
            Node* n = GetNode(nx, ny);
            if (n->walkable)
                list.push_back(n);
        }
    }

    return list;
}

std::vector<Node*> AStar::FindPath(int startX, int startY, int endX, int endY) {
    Node* start = GetNode(startX, startY);
    Node* end = GetNode(endX, endY);

    std::vector<Node*> openList;
    std::vector<Node*> closedList;

    openList.push_back(start);

    while (!openList.empty()) {

        // Select node with smallest f-cost
        Node* current = openList[0];
        for (auto node : openList)
            if (node->fCost() < current->fCost())
                current = node;

        // Path found
        if (current == end) {
            std::vector<Node*> path;
            Node* temp = end;

            while (temp != nullptr) {
                path.push_back(temp);
                temp = temp->parent;
            }

            std::reverse(path.begin(), path.end());
            return path;
        }

        openList.erase(std::remove(openList.begin(), openList.end(), current), openList.end());
        closedList.push_back(current);

        // Explore neighbors
        for (Node* n : GetNeighbors(current)) {

            if (std::find(closedList.begin(), closedList.end(), n) != closedList.end())
                continue;

            int dx = abs(current->x - n->x);
            int dy = abs(current->y - n->y);
            int stepCost = (dx + dy == 2) ? 14 : 10;

            int tentativeG = current->gCost + stepCost;

            if (std::find(openList.begin(), openList.end(), n) == openList.end()
                || tentativeG < n->gCost) {

                n->gCost = tentativeG;
                n->hCost = Heuristic(n, end);
                n->parent = current;

                if (std::find(openList.begin(), openList.end(), n) == openList.end())
                    openList.push_back(n);
            }
        }
    }

    return {};
}
