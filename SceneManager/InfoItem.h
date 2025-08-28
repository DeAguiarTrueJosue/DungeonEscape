#pragma once
#include "IUsableForPlayer.h"

class GameEngine;

class InfoItem : public IUsableForPlayer
{
public:
	InfoItem(GameEngine* ge) : _ge(ge) {};

	void Use() override;

private:
	GameEngine* _ge;
};