#pragma once
#include "Behaviour.h"
#include "IUsableForPlayer.h"
#include <SFML/Graphics.hpp>

class GameEngine;
class Player;

class Room : public te::Behaviour
{
public:
	Room(IUsableForPlayer* item) : _item(item) {};
	~Room();

	friend class GameEngine;

	void Start() override;
	void Update() override;

	void Interact();
	void SetExit() { _exit = true; }
private:
	bool _searched = false;
	bool _exit = false;
	IUsableForPlayer* _item = nullptr;
};