#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

namespace te {
	class InputManager
	{
	public:
		static void StaticInitialize();
		static void StaticTerminate();
		static InputManager* Get();

	public:
		InputManager();
		~InputManager();

		bool IsKeyPressed(sf::Keyboard::Key key);
		bool IsKeyJustPressed(sf::Keyboard::Key key);
		bool IsKeyJustReleased(sf::Keyboard::Key key);

		void LateUpdate();
	private:
		bool keysPressed[(int)sf::Keyboard::Key::Pause + 1];
		bool keysPressedLastFrame[(int)sf::Keyboard::Key::Pause + 1];
	};
}