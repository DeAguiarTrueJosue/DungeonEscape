#pragma once
#include <SFML/Graphics.hpp>
#include "Behaviour.h"

namespace te {
	class Transform : public Behaviour
	{
	public:
		Transform() = default;
		Transform(sf::Vector2f position);
		Transform(sf::Vector2f position, sf::Vector2f scale);

		sf::Vector2f position = sf::Vector2f(0, 0);
		sf::Vector2f scale = sf::Vector2f(1, 1);
	};
}