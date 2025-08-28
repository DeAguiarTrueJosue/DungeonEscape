#pragma once
#include "Behaviour.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include <concepts>

namespace te
{
	class SceneManagement;
	class Transform;

	template<class T, class U>
	concept Derived = std::is_base_of<U, T>::value;

	class GameObject
	{
	public:
		GameObject();
		~GameObject();

		std::vector<Behaviour*> GetBehaviours();

		template<Derived<Behaviour> T>
		T* CreateNewBehaviour(std::unique_ptr<T> newBehaviour)
		{
			_behaviours.push_back(std::move(newBehaviour));
			if (_behaviours[_behaviours.size() - 1]->typeName == "")
			{
				_behaviours[_behaviours.size() - 1]->typeName = typeid(T).name();
			}
			_behaviours[_behaviours.size() - 1]->InitializeBehaviours(this);
			return (T*)_behaviours[_behaviours.size() - 1].get();
		}

		template<Derived<Behaviour> Type>
		Type* GetBehaviourOfType()
		{
			Type* answer = nullptr;
			for (auto& behaviour : _behaviours)
			{
				std::cout << behaviour->typeName << "\n";
				if (!behaviour->typeName.compare(typeid(Type).name()))
				{
					return (Type*)behaviour.get();
				}
			}
			return nullptr;
		}

		void InstantiateGameObject(GameObject*& gameObject);

		Transform* GetTransform();

	private:
		std::vector<std::unique_ptr<Behaviour>> _behaviours;
		Transform* _myTransform;
	};
};