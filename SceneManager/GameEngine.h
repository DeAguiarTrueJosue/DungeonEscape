#pragma once
#include "Behaviour.h"
#include <SFML/Graphics.hpp>
#include <vector>

class Player;
class Room;
namespace te
{
	class Text;
}

class GameEngine : public te::Behaviour
{
public:
	GameEngine(int width, int height);
	~GameEngine();
	void Start() override;
	void Update() override;

	void GenerateMap();
	void SpawnPlayer();
	void CreateHPText();

	void MovePlayer(int x, int y);
	IUsableForPlayer* RandomNewItem();

	void RevealExit();
private:
	std::vector<std::vector<Room*>> map;
	Room* _exit = nullptr;
	int _mapWidth = 0;
	int _mapHeight = 0;
	Player* _player = nullptr;
	te::Text* _HPText = nullptr;
};