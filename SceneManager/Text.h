#pragma once
#include <string>
#include <SFML/Graphics.hpp>
#include "Behaviour.h"
#include "SpriteRenderer.h"

namespace te
{
	class Text : public Behaviour
	{
	public:
		Text(std::string toWrite, sf::Font* font, sf::Vector2f origin = sf::Vector2f(0, 0), int order = 0);
		~Text();

		void Start();
		void Update();

		void SetText(std::string newText);

	private:
		sf::Font* _font;
		std::string _toWrite;
		sf::Vector2f _origin;  
		int _order = 0;

		sf::Text* _text;
		sf::Vector2f _spriteFinalOffset;
	};
}