#pragma once
#include<SFML/Graphics.hpp>
using namespace sf;
class Menu
{
public:
	Font font;
	Text starttext;
	Text highText;
	Sprite menuSprite;
	Texture menuTexture;

	Menu();
	void draw(RenderWindow& window) ;
};

