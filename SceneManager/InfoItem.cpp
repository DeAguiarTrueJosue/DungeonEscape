#include "InfoItem.h"
#include "GameEngine.h"

void InfoItem::Use()
{
	_ge->RevealExit();
}
