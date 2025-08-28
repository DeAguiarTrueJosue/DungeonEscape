#include "Scene.h"

using namespace te;

Scene::Scene(std::string name, int ID)
	: _name(name), _ID(ID)
{
}

Scene::~Scene()
{
	for(GameObject* object : _objects)
	{
		delete object;
	}
}

std::vector<GameObject*>& Scene::GetObjects()
{
	return _objects;
}

std::string Scene::GetName()
{
	return _name;
}

int te::Scene::GetID()
{
	return _ID;
}

GameObject* Scene::CreateNewObject()
{
	_objects.push_back(new GameObject);
	return _objects[_objects.size() - 1];
}
