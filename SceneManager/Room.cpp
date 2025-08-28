#include "Room.h"

Room::~Room()
{
	delete _item;
}

void Room::Start()
{
}

void Room::Update()
{
}

void Room::Interact()
{
	if (_item)
	{
		_item->Use();
		delete _item;
		_item = nullptr;
	}
}
