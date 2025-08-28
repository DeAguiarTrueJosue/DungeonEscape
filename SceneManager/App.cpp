#include "App.h"
#include <SFML/Graphics.hpp>
#include "SpriteRenderer.h"
#include "Transform.h"
#include <iostream>
#include <memory>

te::App::App()
{
	te::SceneManagement::StaticInitialize();
	te::InputManager::StaticInitialize();
	_window = sf::RenderWindow(sf::VideoMode({ 1920, 1080 }), "Try Engine!");
	te::GraphicManager::StaticInitialize(&_window);
}

te::App::~App()
{
	te::SceneManagement::StaticTerminate();
	te::InputManager::StaticTerminate();
	te::GraphicManager::StaticTerminate();
}

void te::App::main()
{
	while (_window.isOpen())
	{
		while (const std::optional event = _window.pollEvent())
		{
			// Request for closing the window
			if (event->is<sf::Event::Closed>()) { _window.close(); }
		}
		if (te::SceneManagement::Get()->GetIsNewScene())
		{
			_activeScene = te::SceneManagement::Get()->GetActiveScene();
			te::GraphicManager::Get()->ClearSprites();
			std::vector<te::GameObject*> objects = _activeScene->GetObjects();
			for (te::GameObject* gameObject : objects)
			{
				std::vector<te::Behaviour*> behaviours = gameObject->GetBehaviours();
				for (auto& behaviour : behaviours)
				{
					behaviour->Start();
				}
			}
		}
		std::vector<te::GameObject*> objects = _activeScene->GetObjects();
		for (te::GameObject* gameObject : objects)
		{
			std::vector<te::Behaviour*> behaviours = gameObject->GetBehaviours();
			for (auto& behaviour : behaviours)
			{
				behaviour->Update();
			}
		}
		te::InputManager::Get()->LateUpdate();
		te::GraphicManager::Get()->LateUpdate();
	}
}
