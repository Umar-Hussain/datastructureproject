#pragma once
#include<SFML/Graphics.hpp>
using namespace sf;
class Menu
{
	Font font;
	Text starttext;
	Text highText;
	Sprite menuSprite;
	Texture menuTexture;
public:
	Menu();
	 void draw(RenderWindow& window) ;
};

