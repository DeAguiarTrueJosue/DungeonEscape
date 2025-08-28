#include "Trap.h"
#include "Player.h"

void Trap::Use()
{
	(*_player)->Damage(_damage);
}
