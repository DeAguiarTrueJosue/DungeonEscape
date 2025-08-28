#include "OptionManager.h"
#include "Transform.h"
#include "InputManager.h"

OptionManager::OptionManager(te::Transform* indicator, sf::Vector2f offset)
	: _playerDecisionTransform(indicator), _offset(offset)
{
	_playerDecisionTransform = indicator;
}

OptionManager::~OptionManager()
{
}

void OptionManager::Start()
{
	_position = 0;
	MovePlayerDecision();
}

void OptionManager::Update()
{
	if (te::InputManager::Get()->IsKeyJustPressed(sf::Keyboard::Key::Up))
	{
		MoveUp();
	}
	else if (te::InputManager::Get()->IsKeyJustPressed(sf::Keyboard::Key::Down))
	{
		MoveDown();
	}
	else if (te::InputManager::Get()->IsKeyJustPressed(sf::Keyboard::Key::Enter))
	{
		Select();
	}
}

void OptionManager::AddButton(Button* button)
{
	_buttons.push_back(button);
}

void OptionManager::MoveUp()
{
	_position--;
	if (_position < 0)
		_position = static_cast<int>(_buttons.size()) - 1;
	MovePlayerDecision();
}

void OptionManager::MoveDown()
{
	_position++;
	if (_position >= static_cast<int>(_buttons.size()))
		_position = 0;
	MovePlayerDecision();
}

void OptionManager::Select()
{
	_buttons[_position]->Click();
}

void OptionManager::MovePlayerDecision()
{
	if (_playerDecisionTransform != nullptr && !_buttons.empty())
	{
		_playerDecisionTransform->position = _buttons[_position]->_transform->position + _offset;
	}
}
