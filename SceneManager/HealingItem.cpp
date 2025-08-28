#include "HealingItem.h"
#include "Player.h"

void HealingItem::Use()
{
	(*_player)->Heal(_heal);
}
