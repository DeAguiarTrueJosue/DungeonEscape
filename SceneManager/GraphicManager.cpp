#include "GraphicManager.h"

namespace te
{
	static GraphicManager* _graphicManager = nullptr;

	void GraphicManager::StaticInitialize(sf::RenderWindow* window)
	{
		if (!_graphicManager)
		{
			_graphicManager = new te::GraphicManager(window);
		}
	}

	void te::GraphicManager::StaticTerminate()
	{
		if (_graphicManager)
		{
			for (const std::vector<sf::Drawable*>& spriteVector : _graphicManager->_sprites)
			{
				for (sf::Drawable* sprite : spriteVector)
				{
					delete sprite;
				}
			}
			delete _graphicManager;
			_graphicManager = nullptr;
		}
	}

	te::GraphicManager* GraphicManager::Get()
	{
		if (!_graphicManager)
		{
			return nullptr;
		}
		return _graphicManager;
	}

	GraphicManager::GraphicManager(sf::RenderWindow* window)
		: _window(window)
	{
	}

	void GraphicManager::LateUpdate()
	{
		_window->clear();
		for (const std::vector<sf::Drawable*>& spriteVector : _sprites)
		{
			for (sf::Drawable* sprite : spriteVector)
			{
				_window->draw(*sprite);
			}
		}
		_window->display();
	}

	void GraphicManager::ClearSprites()
	{
		for (const std::vector<sf::Drawable*>& spriteVector : _sprites)
		{
			for (sf::Drawable* sprite : spriteVector)
			{
				delete sprite;
			}
		}
		_sprites.clear();
	}

	void GraphicManager::AddSpriteToDraw(sf::Drawable* newSprite, int order)
	{
		if (order < 0)
		{
			order = 0;
		}

		if (order >= _sprites.size())
		{
			_sprites.resize(order+1);
		}
		_sprites[order].push_back(newSprite);
		return;
	}
	bool GraphicManager::IsWindowOpen()
	{
		return _window->isOpen();
	}
	sf::RenderWindow* GraphicManager::GetWindow()
	{
		return _window;
	}
}