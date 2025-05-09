#pragma once
#include<SFML/Graphics.hpp>
#include<SFML/Window.hpp>
#include<iostream>

using namespace sf;
class GameOver
{
public:
	Font font;
	Text Restarttext;
	Text mainText;
	Sprite gameOverSprite;
	Texture gameOverTexture;
public:
	GameOver();
	void draw(RenderWindow& window);
};

