#pragma once
#include <functional>
#include "Behaviour.h"

class Button : public te::Behaviour
{
public:
	Button(const std::function<void()> function)
		: _function(function)
	{
	}

	void Click()
	{
		_function();
	}

private:
	const std::function<void()> _function;
};