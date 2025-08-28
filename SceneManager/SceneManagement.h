#pragma once
#include "Scene.h"

namespace te {
	class SceneManagement
	{
	public:
		static void StaticInitialize();
		static void StaticTerminate();
		static SceneManagement* Get();

	public:
		SceneManagement();
		~SceneManagement();

		Scene* GetActiveScene();
		void ChangeScene(std::string name);

		Scene& CreateScene(std::string name);

		bool GetIsNewScene();

		Scene* GetSceneWithGameObject(GameObject* gameObject);

	private:
		std::vector<Scene*> _scenes;
		Scene* _activeScene = nullptr;
		bool _isNewScene = true;
	};
}