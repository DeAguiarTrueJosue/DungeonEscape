#include "Player.h"

void Player::Damage(int amount)
{
	_HP -= amount;
	_HP = (_HP < 0 ? 0 : _HP);
}

void Player::Heal(int amount)
{
	_HP += amount;
	_HP = (_HP > _MaxHP ? _MaxHP : _HP);
}
