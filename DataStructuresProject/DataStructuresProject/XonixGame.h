#pragma once
#include<string>
using namespace std;
#include <SFML/Graphics.hpp>
using namespace sf;
const int M = 25;
const int N = 40;
const int ts = 18;

class Enemy {
public:
    int  dx, dy;
    int x, y;
    Enemy();
    void move(int grid[M][N]);
};

class XonixGame {
private:
    Font font;
    Text scoreText;
    int scores;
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
    XonixGame ();
    void operator= (XonixGame& x);
    bool update(RenderWindow &window, string &gameState);
    void draw(RenderWindow &window);
    int getScores();
};
