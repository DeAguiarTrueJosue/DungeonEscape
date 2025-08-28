#include "GameObject.h"
#include <iostream>
#include "Transform.h"
#include <typeinfo>
#include "SceneManagement.h"

using namespace te;

GameObject::GameObject()
{
	CreateNewBehaviour(std::make_unique<Transform>());
	_myTransform = (Transform*)_behaviours[0].get();
}
GameObject::~GameObject()
{
}

std::vector<Behaviour*> GameObject::GetBehaviours()
{
	std::vector<Behaviour*> ret;
	for (auto& obj : _behaviours)
	{
		ret.push_back(obj.get());
	}
	return ret;
}

void te::GameObject::InstantiateGameObject(GameObject*& gameObject)
{
	Scene* myScene = te::SceneManagement::Get()->GetSceneWithGameObject(this);
	GameObject* newGameObject = myScene->CreateNewObject();
	newGameObject->_behaviours.clear();
	for (auto& behaviour : gameObject->_behaviours)
	{
		newGameObject->CreateNewBehaviour(std::move(behaviour));
	}
	for (auto& behaviour : newGameObject->_behaviours)
	{
		behaviour->Start();
	}
	for (auto& behaviour : newGameObject->_behaviours)
	{
		behaviour->Update();
	}
	delete gameObject;
	gameObject = newGameObject;
}

Transform* te::GameObject::GetTransform()
{
	return _myTransform;
}
