#pragma once
#include "SceneManagement.h"
#include "GraphicManager.h"
#include "InputManager.h"

namespace te {
	class App
	{
	public:
		App();
		~App();

		void main();

	protected:
		te::Scene* _activeScene = nullptr;
		sf::RenderWindow _window;
	};
}