#pragma once
#include "Behaviour.h"
#include "SFML/Graphics.hpp"
#include <string>

namespace te
{
	class SpriteRenderer : public Behaviour
	{
	public:
		SpriteRenderer(std::string texture, sf::Vector2f origin = sf::Vector2f(0, 0), int order = 0, float scale = 1);
		~SpriteRenderer();

		void Start();
		void Update();

		void UpdateTexture(std::string texture);

		sf::Texture _texture;
		sf::Sprite* _sprite = nullptr;
		sf::Vector2f _origin;
		int _order = 0;
		float _scale;

	private:
		bool changed = false;
	};
}