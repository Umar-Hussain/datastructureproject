#include "GameOver.h"
const int rows = 25;
const int cols = 40;
const int pixels = 25;
GameOver::GameOver()
{
	font.loadFromFile("images/Sansation.ttf");
	Restarttext.setFont(font);
	Restarttext.setCharacterSize(50);
	Restarttext.setPosition(220, 150);
	Restarttext.setFillColor(Color::White);
	Restarttext.setString("Restart");
	mainText.setFont(font);
	mainText.setString("Menu");
	mainText.setCharacterSize(50);
	mainText.setFillColor(Color::White);
	mainText.setPosition(220, 250);



	gameOverTexture.loadFromFile("Empty.png");
	gameOverSprite.setTexture(gameOverTexture);
	gameOverSprite.setScale(pixels / 128.0, pixels / 128.0);
}
void GameOver::draw(RenderWindow& window)
{
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols; j++)
		{
			gameOverSprite.setPosition(pixels * j, pixels * i);
			window.draw(gameOverSprite);
		}
	}
	window.draw(Restarttext);
	window.draw(mainText);
}