#include "XonixGame.h"
#include <ctime>
#include<SFML/Graphics.hpp>
#include<iostream>
#include<string>
using namespace std;
Enemy::Enemy() {
    
    x = y = 300;
    dx = 4 - rand() % 8;
    dy = 4 - rand() % 8;
}

void Enemy::move(int grid[M][N]) {
    x += dx;
    if (x < 0 || x >= N * ts || grid[y / ts][x / ts] == 1) {
        dx = -dx;
        x += dx;
    }

    y += dy;
    if (y < 0 || y >= M * ts || grid[y / ts][x / ts] == 1) {
        dy = -dy;
        y += dy;
    }

    // Clamp values to stay within the screen bounds
    if (x < 0) x = 0;
    if (x >= N * ts) x = N * ts - 1;
    if (y < 0) y = 0;
    if (y >= M * ts) y = M * ts - 1;
}



XonixGame::XonixGame()  {
    srand(static_cast<unsigned>(time(0)));
    scores = 0;
    t1.loadFromFile("images/tiles.png");
    t2.loadFromFile("images/gameover.png");
    t3.loadFromFile("images/enemy.png");
    font.loadFromFile("images/Sansation.ttf");
    sTile.setTexture(t1);
    sGameover.setTexture(t2);
    sEnemy.setTexture(t3);
    sGameover.setPosition(100, 100);
    sEnemy.setOrigin(20, 20);
    scoreText.setString("Your Score : "+to_string(scores));
    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setPosition(50, 10);
    scoreText.setFillColor(Color::White);
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            grid[i][j] = (i == 0 || j == 0 || i == M - 1 || j == N - 1) ? 1 : 0;

    x = 0; y = 0; dx = 0; dy = 0;
    timer = 0; delay = 0.07f;
    Game = true;
}

void XonixGame:: operator=(XonixGame &x) {
    srand(static_cast<unsigned>(time(0)));
    scores = 0;
    t1.loadFromFile("images/tiles.png");
    t2.loadFromFile("images/gameover.png");
    t3.loadFromFile("images/enemy.png");
    font.loadFromFile("images/Sansation.ttf");
    sTile.setTexture(t1);
    sGameover.setTexture(t2);
    sEnemy.setTexture(t3);
    sGameover.setPosition(100, 100);
    sEnemy.setOrigin(20, 20);
    scoreText.setString("Your Score : " + to_string(scores));
    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setPosition(50, 10);
    scoreText.setFillColor(Color::White);
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            grid[i][j] = (i == 0 || j == 0 || i == M - 1 || j == N - 1) ? 1 : 0;

    this->x = 0; y = 0; dx = 0; dy = 0;
    timer = 0; delay = 0.07f;
    Game = true;
}


//Copy contructer


void XonixGame::drop(int y, int x) {
    if (grid[y][x] == 0) grid[y][x] = -1;
    if (grid[y - 1][x] == 0) drop(y - 1, x);
    if (grid[y + 1][x] == 0) drop(y + 1, x);
    if (grid[y][x - 1] == 0) drop(y, x - 1);
    if (grid[y][x + 1] == 0) drop(y, x + 1);
}

bool XonixGame::update(RenderWindow& window, string& gameState){
    float time = clock.getElapsedTime().asSeconds();
    clock.restart();
    timer += time;

   
   /* while (window.pollEvent(e)) {
        if (e.type == sf::Event::Closed)
            window.close();

        if (e.type == sf::Event::KeyPressed)
            if (e.key.code == sf::Keyboard::Escape) {
                for (int i = 1; i < M - 1; i++)
                    for (int j = 1; j < N - 1; j++)
                        grid[i][j] = 0;
                x = 10; y = 0; Game = true;
            }
    }*/
    if (Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
        for (int i = 1; i < M - 1; i++)
            for (int j = 1; j < N - 1; j++)
                grid[i][j] = 0;
        x = 10; y = 0; Game = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) { dx = -1; dy = 0; }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) { dx = 1; dy = 0; }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) { dx = 0; dy = -1; }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) { dx = 0; dy = 1; }

    if (!Game) return false;
   

    if (timer > delay) {
        x += dx; y += dy;
        if (x < 0) x = 0; if (x > N - 1) x = N - 1;
        if (y < 0) y = 0; if (y > M - 1) y = M - 1;
        if (grid[y][x] == 2) Game = false;
        if (grid[y][x] == 0)
        {
            grid[y][x] = 2;
            scores++;
        }
        for (int i = 0; i < enemyCount; i++) enemies[i].move(grid);
        timer = 0;
    }
    else if (timer > delay / 1.1)
    {
        for (int i = 0; i < enemyCount; i++) enemies[i].move(grid);
    }


       

    
    if (grid[y][x] == 1) {
        dx = dy = 0;
        for (int i = 0; i < enemyCount; i++) drop(enemies[i].y / ts, enemies[i].x / ts);
        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
                grid[i][j] = (grid[i][j] == -1) ? 0 : 1;
    }

    for (int i = 0; i < enemyCount; i++)
        if (grid[enemies[i].y / ts][enemies[i].x / ts] == 2)
        {

            Game = false;
            gameState = "GameOver";
        }

    return true;
}

void XonixGame::draw(RenderWindow &window) {
   

    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 0) continue;
            if (grid[i][j] == 1) sTile.setTextureRect(sf::IntRect(0, 0, ts, ts));
            if (grid[i][j] == 2) sTile.setTextureRect(sf::IntRect(54, 0, ts, ts));
            sTile.setPosition(j * ts, i * ts);
            window.draw(sTile);
        }

    sTile.setTextureRect(sf::IntRect(36, 0, ts, ts));
    sTile.setPosition(x * ts, y * ts);
    window.draw(sTile);

    sEnemy.rotate(10);
    for (int i = 0; i < enemyCount; i++) {
        sEnemy.setPosition(enemies[i].x, enemies[i].y);
        window.draw(sEnemy);
    }

    if (!Game)
        window.draw(sGameover);
    scoreText.setString("Your Score : " + to_string(scores));;
    window.draw(scoreText);
    
}
int XonixGame:: getScores()
{

    return scores;
}