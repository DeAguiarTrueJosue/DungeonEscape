#include "InputManager.h"
#include "GraphicManager.h"
#include <SFML/Graphics.hpp>
#include <iostream>

using namespace te;

te::InputManager* _inputManager = nullptr;

void InputManager::StaticInitialize()
{
	if (!_inputManager)
	{
		_inputManager = new te::InputManager;
	}
}

void te::InputManager::StaticTerminate()
{
	if (!_inputManager)
	{
		delete _inputManager;
		_inputManager = nullptr;
	}
}

te::InputManager* InputManager::Get()
{
	if (!_inputManager)
	{
		StaticInitialize();
	}
	return _inputManager;
}

InputManager::InputManager()
{
	for (int i = 0; i < 100; i++)
	{
		keysPressed[i] = false;
		keysPressedLastFrame[i] = false;
	};
}

InputManager::~InputManager()
{
}

bool te::InputManager::IsKeyPressed(sf::Keyboard::Key key)
{
	if (sf::Keyboard::isKeyPressed(key))
	{
		return true;
	}
	return false;
}

bool te::InputManager::IsKeyJustPressed(sf::Keyboard::Key key)
{
	if (!keysPressedLastFrame[(int)key] && keysPressed[(int)key])
	{
		return true;
	}
	return false;
}

bool te::InputManager::IsKeyJustReleased(sf::Keyboard::Key key)
{
	if (keysPressedLastFrame[(int)key] && !keysPressed[(int)key])
	{
		return true;
	}
	return false;
}

void te::InputManager::LateUpdate()
{
	for (int key = (int)sf::Keyboard::Key::A; key <= (int)sf::Keyboard::Key::Pause; key++)
	{
		keysPressedLastFrame[(int)key] = keysPressed[(int)key];
		keysPressed[(int)key] = sf::Keyboard::isKeyPressed((sf::Keyboard::Key)key);
	}
}
