#include "IUsableForPlayer.h"
#include "SceneManagement.h"
#include "SpriteRenderer.h"
#include "HealingItem.h"
#include "Player.h"
#include "GameEngine.h"
#include "Transform.h"
#include "InfoItem.h"
#include "Scene.h"
#include "Room.h"
#include "Trap.h"
#include "Text.h"
#include <cstdlib>
#include <ctime>

GameEngine::GameEngine(int width, int height)
	: _mapWidth(width), _mapHeight(height), _player(nullptr)
{
}

GameEngine::~GameEngine()
{
	for(auto& row : map)
	{
		for (auto& room : row)
		{
			delete room;
		}
		row.clear();
	}
	map.clear();
	delete _player;
	delete _HPText;
}

void GameEngine::Start()
{
	GenerateMap();
	SpawnPlayer();
	CreateHPText();
	MovePlayer(0, 0);
}

void GameEngine::Update()
{
}

void GameEngine::GenerateMap()
{
	srand(time(NULL));
	if (!map.empty())
	{
		for (std::vector<Room*>& row : map)
		{
			for (Room* room : row)
			{
				room->_gameObject->GetBehaviourOfType<te::SpriteRenderer>()->UpdateTexture("Images/Tile.png");
				room->_exit = false;
			}
		}
	}
	else
	{
		for (int i = 0; i < _mapHeight; i++)
		{
			std::vector<Room*> newRow;
			for (int j = 0; j < _mapWidth; j++)
			{
				te::GameObject* newRoom = new te::GameObject();
				newRoom->GetTransform()->position = sf::Vector2f(840 + 1080 / _mapWidth * j, 1080 / _mapHeight * i);
				newRoom->GetTransform()->scale = sf::Vector2f(1080 / _mapWidth / 12, 1080 / _mapHeight / 12);
				newRoom->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Tile.png", sf::Vector2f(0, 0), 2));
				newRoom->CreateNewBehaviour(std::make_unique<Room>(RandomNewItem()));
				_gameObject->InstantiateGameObject(newRoom);
				newRow.push_back(newRoom->GetBehaviourOfType<Room>());
			}
			map.push_back(newRow);
		}
	}
	delete map[(_mapHeight - 1) / 2][(_mapWidth - 1) / 2]->_item;
	map[(_mapHeight - 1) / 2][(_mapWidth - 1) / 2]->_item = nullptr;
	int side = rand() % 2;
	if (side == 0)
	{
		_exit = map[(rand() % 2) * (_mapHeight - 1)][rand() % _mapWidth];
		_exit->SetExit();
	}
	else
	{
		_exit = map[rand() % _mapHeight][(rand() % 2) * (_mapWidth - 1)];
		_exit->SetExit();
	}
}

void GameEngine::SpawnPlayer()
{
	if (!_player)
	{
		te::GameObject* playerObject = new te::GameObject();
		playerObject->GetTransform()->scale = sf::Vector2f(1080 / _mapWidth / 12, 1080 / _mapHeight / 12);
		playerObject->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Player.png", sf::Vector2f(0, 0), 3));
		playerObject->CreateNewBehaviour(std::make_unique<Player>());
		_gameObject->InstantiateGameObject(playerObject);
		_player = playerObject->GetBehaviourOfType<Player>();
	}
	_player->coordenates = sf::Vector2f((_mapWidth - 1) / 2, (_mapHeight - 1) / 2);
	_player->_MaxHP = 2 * _mapHeight * _mapWidth;
	_player->_HP = _player->_MaxHP;
}

void GameEngine::CreateHPText()
{
	if (!_HPText)
	{
		te::GameObject* HPTextObject = new te::GameObject();
		HPTextObject->GetTransform()->position = sf::Vector2f(420, 150);
		HPTextObject->GetTransform()->scale = sf::Vector2f(20, 20);
		HPTextObject->CreateNewBehaviour(std::make_unique<te::Text>(std::to_string(_player->_HP) + "/" + std::to_string(_player->_MaxHP), new sf::Font("Fonts/PixelifySans-VariableFont_wght.ttf"), sf::Vector2f(0.5f, 0.5f), 1));
		_gameObject->InstantiateGameObject(HPTextObject);
		_HPText = HPTextObject->GetBehaviourOfType<te::Text>();
	}
	_HPText->SetText(std::to_string(_player->_HP) + "/" + std::to_string(_player->_MaxHP));
}

void GameEngine::MovePlayer(int x, int y)
{
	_player->coordenates += sf::Vector2f(x, y);
	if (_player->coordenates.x >= _mapWidth)
	{
		_player->coordenates.x = _mapWidth - 1;
	}
	else if (_player->coordenates.x < 0)
	{
		_player->coordenates.x = 0;
	}
	if (_player->coordenates.y >= _mapHeight)
	{
		_player->coordenates.y = _mapHeight - 1;
	}
	else if (_player->coordenates.y < 0)
	{
		_player->coordenates.y = 0;
	}
	_player->_transform->position = map[_player->coordenates.y][_player->coordenates.x]->_transform->position;
	map[_player->coordenates.y][_player->coordenates.x]->Interact();
	_HPText->SetText(std::to_string(_player->_HP) + "/" + std::to_string(_player->_MaxHP));
	if (_player->_HP == 0)
	{
		te::SceneManagement::Get()->ChangeScene("Losing");
	}
	else if (map[_player->coordenates.y][_player->coordenates.x]->_exit)
	{
		te::SceneManagement::Get()->ChangeScene("Winnnig");
	}
}

IUsableForPlayer* GameEngine::RandomNewItem()
{
	int decision = rand() % 101;
	if (decision < 50)
	{
		return nullptr;
	}
	else if (decision < 65)
	{
		return new HealingItem(&_player, rand() % _mapHeight * _mapWidth / 2);
	}
	else if (decision < 95) {
		return new Trap(&_player, rand() % 11);
	}
	else
	{
		return new InfoItem(this);
	}
	return nullptr;
}

void GameEngine::RevealExit()
{
	_exit->_gameObject->GetBehaviourOfType<te::SpriteRenderer>()->UpdateTexture("Images/ExitTile.png");
}
