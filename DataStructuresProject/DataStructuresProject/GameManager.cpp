#include "GameManager.h"


GameManager::GameManager()
    : window(sf::VideoMode(N* ts, M* ts), "Xonix Full Game!"),
    game(window), gameState("Menu") {

    font.loadFromFile("images/Sansation.ttf");
    titleText.setFont(font);
    titleText.setString("XONIX GAME");
    titleText.setCharacterSize(50);
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(100, 100);

    startText.setFont(font);
    startText.setString("Press Enter to Start");
    startText.setCharacterSize(30);
    startText.setFillColor(sf::Color::Yellow);
    startText.setPosition(100, 200);
}

void GameManager::run() {
    while (window.isOpen()) {
        if (gameState == "Menu")
        {
            menu.draw(window);
        }
    }
}

