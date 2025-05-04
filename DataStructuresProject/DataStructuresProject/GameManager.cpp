#include "GameManager.h"


GameManager::GameManager()
    : window(sf::VideoMode(N* ts, M* ts), "Xonix Full Game!"),
     gameState("Login") {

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
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();
            if (gameState == "Login")
            {
                userManager.handleEvent(event);
            }
        }
        window.clear();
        if (gameState == "Login")
        {
            
                
            
            
           if (userManager.getLogin()) {


                gameState = "Menu";
            }


            userManager.draw(window);
        }
        
        if (gameState == "Menu")
        {
            menu.draw(window);
            if (Keyboard::isKeyPressed(Keyboard::S))
            {
            gameState="Game";
            }
           
        }
        else if(gameState=="Game")
        {
            game.update(window);
            game.draw(window);
        }
        
        window.display();
        
    }
}

