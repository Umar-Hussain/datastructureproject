#include "Menu.h"
#include"SFML/Graphics.hpp"
const int rows = 25;
const int cols = 40;
const int pixels = 18;

Menu::Menu()
{

	font.loadFromFile("images/Sansation.ttf");
	starttext.setFont(font);
	starttext.setCharacterSize(50);
	starttext.setPosition(220, 150);
	starttext.setFillColor(Color::White);
	starttext.setString("Start Game");
	highText.setFont(font);
	highText.setString("HighScores");
	highText.setCharacterSize(50);
	highText.setFillColor(Color::White);
	highText.setPosition(220, 250);
	menuTexture.loadFromFile("Empty.png");
	menuSprite.setTexture(menuTexture);

	menuSprite.setScale(pixels / 128.0, pixels / 128.0);;
}
void Menu::draw(RenderWindow& window)
{
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols; j++)
		{
			menuSprite.setPosition(pixels * j, pixels * i);
			window.draw(menuSprite);
		}
	}

	window.draw(starttext);
	window.draw(highText);
}
