#include "GameManager.h"
using namespace std;
string gameState="Login";
bool isSaved = false;
GameManager::GameManager()
    : window(sf::VideoMode(N* ts, M* ts), "Xonix Full Game!")
      {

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



            int xPos = sf::Mouse::getPosition(window).x;
            int yPos = Mouse::getPosition(window).y;
            FloatRect textBounds = menu.starttext.getGlobalBounds();
            if (textBounds.contains(static_cast<float>(xPos), static_cast<float>(yPos))) {
                if (Mouse::isButtonPressed(Mouse::Right))
                    gameState = "Game";

                menu.starttext.setFillColor(sf::Color::Red);
            }
            else {
                menu.starttext.setFillColor(sf::Color::White);
            }


            //////Menu Rendering (Stat Game)
            xPos = sf::Mouse::getPosition(window).x;
            yPos = Mouse::getPosition(window).y;
            textBounds = menu.highText.getGlobalBounds();
            if (textBounds.contains(static_cast<float>(xPos), static_cast<float>(yPos))) {
                if (Mouse::isButtonPressed(Mouse::Right))
                    gameState = "HighScores";

                menu.highText.setFillColor(Color::Red);
            }
            else {
                menu.highText.setFillColor(Color::White);
            }

            menu.draw(window);
            if (Keyboard::isKeyPressed(Keyboard::S))
            {

                gameState = "Game";
            }
        
            menu.draw(window);
            if (Keyboard::isKeyPressed(Keyboard::S))
            {
            gameState="Game";
            }
           
        }
        else if(gameState=="Game")
        {
            game.update(window,gameState);
            game.draw(window);

        }
        else if (gameState == "GameOver")
        {
            if (!isSaved) {
                leaderBoard.updateScore(userManager.getUsername(), game.getScores());
                cout << userManager.getUsername() << game.getScores() << endl;
                isSaved = true;
            }
            Font font;
            Text text;
            font.loadFromFile("images/Sansation.ttf");
            text.setFont(font);
            text.setString("Your Score : " + to_string(game.getScores()));
            text.setCharacterSize(40);
            text.setPosition(150, 100);;


            int xPos = sf::Mouse::getPosition(window).x;
            int yPos = Mouse::getPosition(window).y;
            FloatRect textBounds = gameOver.Restarttext.getGlobalBounds();
            if (textBounds.contains(static_cast<float>(xPos), static_cast<float>(yPos))) {
                if (Mouse::isButtonPressed(Mouse::Right)) {
                    gameState = "Game";
                    XonixGame g;
                    game = g;

                }
                gameOver.Restarttext.setFillColor(sf::Color::Red);
            }
            else {
                gameOver.Restarttext.setFillColor((sf::Color::White));
            }

            int x = Mouse::getPosition(window).x;
            int y = Mouse::getPosition(window).y;
            textBounds = gameOver.mainText.getGlobalBounds();
            if (textBounds.contains(static_cast<float>(x), static_cast<float>(y))) {
                if (Mouse::isButtonPressed(Mouse::Right)) {
                    gameState = "Menu";

                }
                gameOver.mainText.setFillColor(sf::Color::Red);
            }
            else {
                gameOver.mainText.setFillColor(sf::Color::White);
            }


            gameOver.draw(window);
            window.draw(text);
        }
        else if (gameState == "HighScores")
        {
            leaderBoard.draw(window);
            if (Keyboard::isKeyPressed(Keyboard::Escape))
                gameState = "Menu";;
        }
        
        window.display();
        
    }
}

