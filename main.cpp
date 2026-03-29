#include "SFML/Graphics.hpp"
#include <iostream>
#include <vector>

#pragma region Enums
enum STATE {
    OPEN,
    WALL,
    START,
    TARGET,
    VISITED,
    PATH
};

enum GameState {
    EDIT,
    FINDING
};

#pragma endregion

//Node data
struct Node {
    int G;
    int H;
    int F;

    STATE st;

    int px = -1;
    int py = -1;

    void updateF() {
        F = G + H;
    }
};

int absol(int a) {
    if (a < 0) return -1 * a;
    else return a;
}

int heuristic(int x, int y, int tx, int ty) {
    return absol(x - tx) + absol(y - ty);
}

std::vector<sf::Vector2i> getNeighbors(int x, int y, int GW, int GH) {
    std::vector<sf::Vector2i> neighbors;
    if (x > 0)          neighbors.push_back(sf::Vector2i(x - 1, y));
    if (x < GW - 1)     neighbors.push_back(sf::Vector2i(x + 1, y));
    if (y > 0)          neighbors.push_back(sf::Vector2i(x, y - 1));
    if (y < GH - 1)     neighbors.push_back(sf::Vector2i(x, y + 1));
    return neighbors;
}

void clearNodes(Node*** grid, int GW, int GH) {
    for (int y = 0; y < GH; y++) {
        for (int x = 0; x < GH; x++) {
            (*grid)[y][x].G = 0;
            (*grid)[y][x].px = -1;
            (*grid)[y][x].py = -1;
            if ((*grid)[y][x].st == VISITED || (*grid)[y][x].st == PATH) (*grid)[y][x].st = OPEN;
        }
    }
}

int main()
{
    //Allocate array
    const int GW = 40, GH = 40, scale = 20;
    Node** grid = new Node * [GH];
    for (int i = 0; i < GH; i++)
        grid[i] = new Node[GW];

    //Initial target/state coords
    int targetX = 32;
    int targetY = 10;
    int startX = 10;
    int startY = 32;

    STATE currBlock = WALL;

    //Init arrays
    for (int y = 0; y < GH; y++) {
        for (int x = 0; x < GH; x++) {
            if (x == startX && y == startY) {
                grid[y][x].st = START;
            }
            else if (x == targetX && y == targetY) {
                grid[y][x].st = TARGET;
            }
            else grid[y][x].st = OPEN;
        }
    }

    std::cout << "Use scroll wheel to change block type.\nPress space to start / stop search.\nUse left mouse button to draw cell types.\n";

    //Resetting for A*
    std::vector<sf::Vector2i> openList;
    grid[startY][startX].G = 0;
    grid[startY][startX].H = heuristic(startX, startY, targetX, targetY);
    grid[startY][startX].updateF();
    openList.push_back(sf::Vector2i(startX, startY));
    bool targetFound = false;

    //Game State
    GameState gst = EDIT;

    //Window Setup
    sf::RenderWindow window(sf::VideoMode(GW * scale, GH * scale), "A* Demonstration");
    window.setFramerateLimit(60);

    //Drawing
    sf::RectangleShape cell(sf::Vector2f(scale, scale));
    cell.setFillColor(sf::Color::White);
    cell.setOutlineColor(sf::Color::Black);
    cell.setOutlineThickness(2);

    while (window.isOpen())
    {
        //Scroll Event
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::MouseWheelScrolled) {
                if (event.mouseWheelScroll.delta > 0) {
                    if (currBlock == TARGET)
                        currBlock = OPEN;
                    else currBlock = (STATE)(currBlock + 1);
                }
                else {
                    if (currBlock == OPEN)
                        currBlock = TARGET;
                    else currBlock = (STATE)(currBlock - 1);
                }
                std::string outputStr;

                switch (currBlock) {
                case OPEN:
                    outputStr = "OPEN";
                    break;
                case WALL:
                    outputStr = "WALL";
                    break;
                case TARGET:
                    outputStr = "TARGET";
                    break;
                case START:
                    outputStr = "START";
                    break;
                }

                std::cout << "Block Type: " << outputStr << std::endl;
            }
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Space) {
                    if (gst == EDIT) {
                        gst = FINDING;
                        if (targetFound) {
                            clearNodes(&grid, GW, GH);
                            openList.clear();
                            grid[startY][startX].G = 0;
                            grid[startY][startX].H = heuristic(startX, startY, targetX, targetY);
                            grid[startY][startX].updateF();
                            openList.push_back(sf::Vector2i(startX, startY));
                            targetFound = false;
                        }
                    }
                    else if (gst == FINDING) {
                        if (targetFound) {
                            clearNodes(&grid, GW, GH);
                            openList.clear();
                            grid[startY][startX].G = 0;
                            grid[startY][startX].H = heuristic(startX, startY, targetX, targetY);
                            grid[startY][startX].updateF();
                            openList.push_back(sf::Vector2i(startX, startY));
                            targetFound = false;
                        }
                        gst = EDIT;
                    }
                }
                if (event.key.code == sf::Keyboard::Escape) {
                    window.close();
                }
                if (gst == EDIT && event.key.code == sf::Keyboard::C) {
                    clearNodes(&grid, GW, GH);
                    openList.clear();
                    openList.push_back(sf::Vector2i(startX, startY));
                    targetFound = false;
                }
            }
        }

        //Drawing
        if (gst == EDIT && sf::Mouse::isButtonPressed(sf::Mouse::Button(0))) {
            sf::Vector2i mpos = sf::Mouse::getPosition(window);
            mpos.x /= scale;
            mpos.y /= scale;
            switch (currBlock) {
            case TARGET:
                grid[targetY][targetX].st = OPEN;
                targetX = mpos.x;
                targetY = mpos.y;
                grid[targetY][targetX].st = TARGET;
                clearNodes(&grid, GW, GH);
                openList.clear();
                grid[startY][startX].G = 0;
                grid[startY][startX].H = heuristic(startX, startY, targetX, targetY);
                grid[startY][startX].updateF();
                openList.push_back(sf::Vector2i(startX, startY));
                targetFound = false;
                break;
            case START:
                grid[startY][startX].st = OPEN;
                startX = mpos.x;
                startY = mpos.y;
                grid[startY][startX].st = START;
                clearNodes(&grid, GW, GH);
                openList.clear();
                grid[startY][startX].G = 0;
                grid[startY][startX].H = heuristic(startX, startY, targetX, targetY);
                grid[startY][startX].updateF();
                openList.push_back(sf::Vector2i(startX, startY));
                targetFound = false;
                break;

            default:
                grid[mpos.y][mpos.x].st = currBlock;
            }
        }

        //A* Algorithm
        if (gst == FINDING && !openList.empty()) {
            //Find node with smallest F
            int bestInd = 0;
            for (int i = 1; i < openList.size(); i++) {
                int x = openList[i].x, y = openList[i].y;
                int bestX = openList[bestInd].x, bestY = openList[bestInd].y;
                if (grid[y][x].F < grid[bestY][bestX].F) {
                    bestInd = i;
                }
            }
            sf::Vector2i curr = openList[bestInd];
            openList.erase(openList.begin() + bestInd);

            if (curr.x == targetX && curr.y == targetY) {
                targetFound = true;
                gst = EDIT;

                //Reconstruct path here
                int x = targetX, y = targetY;
                while (!(x == startX && y == startY)) {
                    if (grid[y][x].st != TARGET)
                        grid[y][x].st = PATH;

                    int tmpX = grid[y][x].px;
                    int tmpY = grid[y][x].py;
                    x = tmpX;
                    y = tmpY;
                }
            }
            else {
                if (grid[curr.y][curr.x].st != START)
                    grid[curr.y][curr.x].st = VISITED;

                std::vector<sf::Vector2i> neighbors = getNeighbors(curr.x, curr.y, GW, GH);
                for (sf::Vector2i& neigh : neighbors) {
                    int nx = neigh.x, ny = neigh.y;
                    if (grid[ny][nx].st == WALL || grid[ny][nx].st == VISITED)
                        continue;

                    int tentG = grid[curr.y][curr.x].G + 1;

                    bool inOpenList = false;
                    for (sf::Vector2i& c : openList) {
                        if (c.x == nx && c.y == ny) {
                            inOpenList = true;
                            break;
                        }
                    }

                    if (!inOpenList || tentG < grid[ny][nx].G) {
                        grid[ny][nx].G = tentG;
                        grid[ny][nx].H = heuristic(nx, ny, targetX, targetY);
                        grid[ny][nx].updateF();

                        //Store parent info here for path reconstruction
                        grid[ny][nx].px = curr.x;
                        grid[ny][nx].py = curr.y;

                        if (!inOpenList) {
                            openList.push_back(sf::Vector2i(nx, ny));
                        }
                    }
                }
            }
        }

        //Rendering
        window.clear(sf::Color::Black);
        for (int y = 0; y < GH; y++) {
            for (int x = 0; x < GW; x++) {
                switch (grid[y][x].st) {
                case VISITED:
                    cell.setFillColor(sf::Color::Blue);
                    break;
                case WALL:
                    cell.setFillColor(sf::Color::Black);
                    break;
                case START:
                    cell.setFillColor(sf::Color::Green);
                    break;
                case TARGET:
                    cell.setFillColor(sf::Color::Yellow);
                    break;
                case PATH:
                    cell.setFillColor(sf::Color::Red);
                    break;
                default:
                    cell.setFillColor(sf::Color::White);
                }

                cell.setPosition(sf::Vector2f(x * scale, y * scale));
                window.draw(cell);
            }
        }
        window.display();
    }

    //Free up memory && EOP
    for (int i = 0; i < GH; i++)
        delete[] grid[i];
    delete[] grid;

    //system("pause");
    return 0;
}