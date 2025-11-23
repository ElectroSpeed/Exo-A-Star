#include <iostream>
#include <random>
#include "AStar.h"

int main() {
    const int W = 100, H = 100;
    AStar astar(W, H);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> rnd(0.0f, 1.0f);

    float density = 0.25f;

    int startX = 2, startY = 2;
    int endX = 97, endY = 97;

    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            if (!(x == startX && y == startY) && !(x == endX && y == endY))
                if (rnd(gen) < density)
                    astar.AddObstacle(x, y);

    auto path = astar.FindPath(startX, startY, endX, endY);

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {

            Node* n = astar.GetNode(x, y);

            if (x == startX && y == startY) { std::cout << "S"; continue; }
            if (x == endX && y == endY)     { std::cout << "E"; continue; }

            bool onPath = false;
            for (auto p : path)
                if (p->x == x && p->y == y)
                    onPath = true;

            if (onPath) std::cout << "*";
            else if (!n->walkable) std::cout << "#";
            else std::cout << ".";
        }
        std::cout << "\n";
    }
}
