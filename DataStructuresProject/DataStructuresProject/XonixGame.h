#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;
const int M = 25;
const int N = 40;
const int ts = 18;

class Enemy {
public:
    int x, y, dx, dy;
    int grid[M][N];
    Enemy();
    void move();
};

class XonixGame {
private:
    RenderWindow& window;
    Texture t1, t2, t3;
    Sprite sTile, sGameover, sEnemy;
    int grid[M][N];
  
    Enemy enemies[10];
    int enemyCount = 4;

    int x, y, dx, dy;
    float timer, delay;
    sf::Clock clock;
    bool Game;

    void drop(int y, int x);

public:
    XonixGame(sf::RenderWindow& win);
    bool update();
    void draw();
};
