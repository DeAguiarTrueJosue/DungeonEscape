#include "SpriteRenderer.h"
#include "GraphicManager.h"
#include "Transform.h"

using namespace te;

SpriteRenderer::SpriteRenderer(std::string fileName, sf::Vector2f origin, int order, float scale)
	: _origin(origin), _order(order), _scale(scale)
{
	if (!_texture.loadFromFile(fileName))
	{
		//Remove this behaviour from game object
		return;
	}
}

SpriteRenderer::~SpriteRenderer()
{
	delete _sprite;
}

void SpriteRenderer::Start()
{
	_sprite = new sf::Sprite(_texture);
	GraphicManager::Get()->AddSpriteToDraw(_sprite, _order);
	_sprite->setOrigin(sf::Vector2f(_texture.getSize().x * _origin.x, _texture.getSize().y * _origin.y));
}

void SpriteRenderer::Update()
{
	_sprite->setPosition(_transform->position);
	_sprite->setScale(_transform->scale * _scale);
	if (changed)
	{
		changed = false;
		_sprite->setTexture(_texture);
		_sprite->setOrigin(sf::Vector2f(_texture.getSize().x * _origin.x, _texture.getSize().y * _origin.y));
	}
}

void te::SpriteRenderer::UpdateTexture(std::string fileName)
{
	if (!_texture.loadFromFile(fileName))
	{
		//Remove this behaviour from game object
		return;
	}
	changed = true;
}

