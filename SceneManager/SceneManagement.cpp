#include "SceneManagement.h"

using namespace te;

te::SceneManagement* _sceneManagement = nullptr;

void SceneManagement::StaticInitialize()
{
	if (!_sceneManagement)
	{
		_sceneManagement = new te::SceneManagement;
	}
}

void te::SceneManagement::StaticTerminate()
{
	if (!_sceneManagement)
	{
		delete _sceneManagement;
		_sceneManagement = nullptr;
	}
}

te::SceneManagement* SceneManagement::Get()
{
	if (!_sceneManagement)
	{
		StaticInitialize();
	}
	return _sceneManagement;
}

SceneManagement::SceneManagement()
{
}

SceneManagement::~SceneManagement()
{
}

Scene* SceneManagement::GetActiveScene()
{
	return _activeScene;
}

void SceneManagement::ChangeScene(std::string name)
{
	for (Scene* scene : _scenes)
	{
		if (scene->GetName() == name)
		{
			_isNewScene = true;
			_activeScene = scene;
			return;
		}
	}
}

Scene& SceneManagement::CreateScene(std::string name)
{
	_scenes.push_back(new Scene(name, (int)_scenes.size() + 1));
	if (_scenes.size() == 1)
	{
		_activeScene = _scenes[0];
	}
	return *_scenes[_scenes.size() - 1];
}

bool te::SceneManagement::GetIsNewScene()
{
	bool temp = _isNewScene;
	_isNewScene = false;
	return temp;
}

Scene* te::SceneManagement::GetSceneWithGameObject(GameObject* gameObject)
{
	for (Scene* scene : _scenes)
	{
		for (GameObject* object : scene->GetObjects())
		{
			if (object == gameObject)
			{
				return scene;
			}
		}
	}
	return nullptr;
}

