#pragma once
#include "IUsableForPlayer.h"

class Trap : public IUsableForPlayer
{
public:
	Trap(Player** player, int damage) : _player(player), _damage(damage) {};

	void Use() override;
private:
	Player** _player;
	int _damage;
};