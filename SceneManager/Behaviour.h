#pragma once
#include <string>

namespace te {
	class GameObject;
	class Transform;

	class Behaviour
	{
	public:
		Behaviour();
		~Behaviour();

		virtual void Start();
		virtual void FixedUpdate();
		virtual void Update();

		void InitializeBehaviours(GameObject* gameObject);

		std::string typeName = "";

		GameObject* _gameObject = nullptr;
		Transform* _transform = nullptr;
	};
}