#pragma once
#include "GameObject.h"
#include <string>
#include <vector>

namespace te {
	class Scene
	{
	public:
		Scene(std::string name, int ID);
		~Scene();

		std::vector<GameObject*>& GetObjects();
		std::string GetName();
		int GetID();

		GameObject* CreateNewObject();

	private:
		std::string _name;
		int _ID;

		std::vector<GameObject*> _objects;
	};
}