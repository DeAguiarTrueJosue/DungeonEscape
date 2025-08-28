#pragma once
#include "Behaviour.h"
#include <SFML/Graphics.hpp>

class GameEngine;

class Player : public te::Behaviour
{
public:
	void Damage(int amount);
	void Heal(int amount);

	friend class GameEngine;
private:
	int _MaxHP = 100;
	int _HP = 100;
	sf::Vector2f coordenates = sf::Vector2f(0, 0);
};