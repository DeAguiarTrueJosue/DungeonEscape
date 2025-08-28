#pragma once
#include <vector>
#include "Button.h"
#include "Behaviour.h"
#include "Transform.h"

class OptionManager : public te::Behaviour
{
public:
	OptionManager(te::Transform* indicator, sf::Vector2f offset = sf::Vector2f(0, 0));
	~OptionManager();

	void Start();
	void Update();

	void AddButton(Button* button);
	void MoveUp();
	void MoveDown();
	void MovePlayerDecision();
	void Select();

private:
	int _position{};
	std::vector<Button*> _buttons;
	te::Transform* _playerDecisionTransform = nullptr;
	sf::Vector2f _offset;
};