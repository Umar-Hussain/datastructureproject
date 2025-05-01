#pragma once
#include <SFML/Graphics.hpp>
#include <time.h>
#include"XonixGame.h"
using namespace sf;
#include"Menu.h"
class GameManager {
private:
    RenderWindow window;
    XonixGame game;
    Menu menu;
    String gameState;
    Font font;
    Text titleText, startText;

   

public:
    GameManager();
    void run();
};