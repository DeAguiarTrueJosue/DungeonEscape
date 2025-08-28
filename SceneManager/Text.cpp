#include "Text.h"
#include "GraphicManager.h"
#include "Transform.h"
#include "Behaviour.h"
#include "GameObject.h"

using namespace te;

te::Text::Text(std::string toWrite, sf::Font* font, sf::Vector2f origin, int order)
	: _toWrite(toWrite), _font(font), _text(nullptr), _order(order), _origin(origin)
{
}

te::Text::~Text()
{
}

void te::Text::Start()
{
	_text = new sf::Text(*_font, _toWrite);
	GraphicManager::Get()->AddSpriteToDraw(_text, _order);
	_text->setCharacterSize(4 * _transform->scale.y);
	_text->setOrigin(sf::Vector2f(_origin.x * _text->getGlobalBounds().size.x, _origin.y * _text->getGlobalBounds().size.y + _text->getGlobalBounds().size.y * 0.5f));
	
}

void Text::Update()
{
	_text->setPosition(_transform->position);
}

void te::Text::SetText(std::string newText)
{
	_toWrite = newText;
	_text->setString(_toWrite);
	_text->setOrigin(sf::Vector2f(_origin.x * _text->getGlobalBounds().size.x, _origin.y * _text->getGlobalBounds().size.y + _text->getGlobalBounds().size.y * 0.5f));
}