#pragma once
#include "IUsableForPlayer.h"

class HealingItem : public IUsableForPlayer
{
public:
	HealingItem(Player** player, int heal) : _player(player), _heal(heal) {};

	void Use() override;
private:
	Player** _player;
	int _heal = 0;
};