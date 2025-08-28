#include "Transform.h"

te::Transform::Transform(sf::Vector2f position)
	:position(position) {
}

te::Transform::Transform(sf::Vector2f position, sf::Vector2f scale)
	:position(position), scale(scale) {
}