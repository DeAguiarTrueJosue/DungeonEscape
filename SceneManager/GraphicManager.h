#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

namespace te {
	class GraphicManager
	{
	public:
		static void StaticInitialize(sf::RenderWindow* window);
		static void StaticTerminate();
		static GraphicManager* Get();

	public:
		GraphicManager(sf::RenderWindow* window);
		void LateUpdate();

		void ClearSprites();
		void AddSpriteToDraw(sf::Drawable* newSprite, int order = 0);

		bool IsWindowOpen();
		sf::RenderWindow* GetWindow();
	private:
		std::vector<std::vector<sf::Drawable*>> _sprites;
		sf::RenderWindow* _window;
	};
}