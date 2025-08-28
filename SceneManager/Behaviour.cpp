#include "Behaviour.h"
#include "GameObject.h"
#include "Transform.h"
#include <typeinfo>

using namespace te;

Behaviour::Behaviour() {}
Behaviour::~Behaviour() {}
void Behaviour::Start() {}
void Behaviour::FixedUpdate() {}
void Behaviour::Update() {}

void Behaviour::InitializeBehaviours(GameObject* gameObject)
{
	_gameObject = gameObject;
	_transform = _gameObject->GetBehaviourOfType<Transform>();
}