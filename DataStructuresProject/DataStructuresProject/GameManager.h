#pragma once
#include <SFML/Graphics.hpp>
#include <time.h>
#include"XonixGame.h"
#include"UserManager.h"
#include"GameOver.h"
using namespace sf;
#include"Menu.h"
#include"LeaderBoard.h"
class GameManager {
private:
    Leaderboard leaderBoard;
    GameOver gameOver;
    RenderWindow window;
    XonixGame game;
    UserManager userManager;
    Menu menu;
   
    Font font;
    Text titleText, startText;

   

public:
   
    GameManager();
    void run();
};