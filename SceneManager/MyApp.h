#pragma once
#include "SpriteRenderer.h"
#include "Transform.h"
#include "App.h"
#include "Button.h"
#include "OptionManager.h"
#include "Text.h"
#include "Player.h"
#include "Room.h"
#include "GameEngine.h"
#include <functional>

class MyApp : public te::App
{
private:
	sf::Font _font = sf::Font("Fonts/PixelifySans-VariableFont_wght.ttf");
public:
	MyApp()
		: te::App()
	{
		//Creating main menu scene
		te::Scene& menuScene = te::SceneManagement::Get()->CreateScene("Menu");
		{
			te::GameObject* title = menuScene.CreateNewObject();
			title->GetTransform()->position = sf::Vector2f(960, 200);
			title->GetTransform()->scale = sf::Vector2f(20, 20);
			title->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Title.png", sf::Vector2f(0.5f, 0.5f), 1));

			te::GameObject* startButton = menuScene.CreateNewObject();
			startButton->GetTransform()->position = sf::Vector2f(960, 540);
			startButton->GetTransform()->scale = sf::Vector2f(10, 10);
			startButton->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Button.png", sf::Vector2f(0.5f, 0.5f), 1));
			startButton->CreateNewBehaviour(std::make_unique<te::Text>("START GAME", &_font, sf::Vector2f(0.5f, 0.5f), 1));
			startButton->CreateNewBehaviour(std::make_unique<Button>([ptr = te::SceneManagement::Get()]() { ptr->ChangeScene("Gameplay"); }));

			te::GameObject* exitButton = menuScene.CreateNewObject();
			exitButton->GetTransform()->position = sf::Vector2f(960, 800);
			exitButton->GetTransform()->scale = sf::Vector2f(10, 10);
			exitButton->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Button.png", sf::Vector2f(0.5f, 0.5f), 1));
			exitButton->CreateNewBehaviour(std::make_unique<te::Text>("EXIT", &_font, sf::Vector2f(0.5f, 0.5f), 1));
			exitButton->CreateNewBehaviour(std::make_unique<Button>([ptr = te::GraphicManager::Get()]() { ptr->GetWindow()->close(); }));

			te::GameObject* playerDecision = menuScene.CreateNewObject();
			playerDecision->GetTransform()->scale = sf::Vector2f(10, 10);
			playerDecision->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/PlayerDecision.png", sf::Vector2f(0.5f, 0.5f), 1));

			te::GameObject* optionManagerObject = menuScene.CreateNewObject();
			optionManagerObject->CreateNewBehaviour(std::make_unique<OptionManager>(playerDecision->GetTransform(), sf::Vector2f(0, 0)));
			OptionManager* optionManager = optionManagerObject->GetBehaviourOfType<OptionManager>();
			optionManager->AddButton(startButton->GetBehaviourOfType<Button>());
			optionManager->AddButton(exitButton->GetBehaviourOfType<Button>());
		}
		//Creating gameplay scene
		te::Scene& gameplayScene = te::SceneManagement::Get()->CreateScene("Gameplay");
		{
			te::GameObject* upButton = gameplayScene.CreateNewObject();
			upButton->GetTransform()->position = sf::Vector2f(420, 405);
			upButton->GetTransform()->scale = sf::Vector2f(10, 10);
			upButton->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Button.png", sf::Vector2f(0.5f, 0.5f), 1));
			upButton->CreateNewBehaviour(std::make_unique<te::Text>("UP", &_font, sf::Vector2f(0.5f, 0.5f), 1));
			 
			te::GameObject* downButton = gameplayScene.CreateNewObject();
			downButton->GetTransform()->position = sf::Vector2f(420, 540);
			downButton->GetTransform()->scale = sf::Vector2f(10, 10);
			downButton->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Button.png", sf::Vector2f(0.5f, 0.5f), 1));
			downButton->CreateNewBehaviour(std::make_unique<te::Text>("DOWN", &_font, sf::Vector2f(0.5f, 0.5f), 1));

			te::GameObject* leftButton = gameplayScene.CreateNewObject();
			leftButton->GetTransform()->position = sf::Vector2f(420, 675);
			leftButton->GetTransform()->scale = sf::Vector2f(10, 10);
			leftButton->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Button.png", sf::Vector2f(0.5f, 0.5f), 1));
			leftButton->CreateNewBehaviour(std::make_unique<te::Text>("LEFT", &_font, sf::Vector2f(0.5f, 0.5f), 1));

			te::GameObject* rightButton = gameplayScene.CreateNewObject();
			rightButton->GetTransform()->position = sf::Vector2f(420, 810);
			rightButton->GetTransform()->scale = sf::Vector2f(10, 10);
			rightButton->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Button.png", sf::Vector2f(0.5f, 0.5f), 1));
			rightButton->CreateNewBehaviour(std::make_unique<te::Text>("RIGHT", &_font, sf::Vector2f(0.5f, 0.5f), 1));

			te::GameObject* backButton = gameplayScene.CreateNewObject();
			backButton->GetTransform()->position = sf::Vector2f(420, 945);
			backButton->GetTransform()->scale = sf::Vector2f(10, 10);
			backButton->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Button.png", sf::Vector2f(0.5f, 0.5f), 1));
			backButton->CreateNewBehaviour(std::make_unique<te::Text>("BACK", &_font, sf::Vector2f(0.5f, 0.5f), 1));
			backButton->CreateNewBehaviour(std::make_unique<Button>([ptr = te::SceneManagement::Get()]() { ptr->ChangeScene("Menu"); }));

			te::GameObject* playerDecision = gameplayScene.CreateNewObject();
			playerDecision->GetTransform()->scale = sf::Vector2f(10, 10);
			playerDecision->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/PlayerDecision.png", sf::Vector2f(0.5f, 0.5f), 1));

			te::GameObject* gameEngine = gameplayScene.CreateNewObject();
			gameEngine->CreateNewBehaviour(std::make_unique<GameEngine>(5, 5));

			upButton->CreateNewBehaviour(std::make_unique<Button>([ptr = gameEngine->GetBehaviourOfType<GameEngine>()]() { ptr->MovePlayer(0, -1); }));
			downButton->CreateNewBehaviour(std::make_unique<Button>([ptr = gameEngine->GetBehaviourOfType<GameEngine>()]() { ptr->MovePlayer(0, 1); }));
			leftButton->CreateNewBehaviour(std::make_unique<Button>([ptr = gameEngine->GetBehaviourOfType<GameEngine>()]() { ptr->MovePlayer(-1, 0); }));
			rightButton->CreateNewBehaviour(std::make_unique<Button>([ptr = gameEngine->GetBehaviourOfType<GameEngine>()]() { ptr->MovePlayer(1, 0); }));

			te::GameObject* optionManagerObject = gameplayScene.CreateNewObject();
			optionManagerObject->CreateNewBehaviour(std::make_unique<OptionManager>(playerDecision->GetTransform(), sf::Vector2f(0, 0)));
			OptionManager* optionManager = optionManagerObject->GetBehaviourOfType<OptionManager>();
			optionManager->AddButton(upButton->GetBehaviourOfType<Button>());
			optionManager->AddButton(downButton->GetBehaviourOfType<Button>());
			optionManager->AddButton(leftButton->GetBehaviourOfType<Button>());
			optionManager->AddButton(rightButton->GetBehaviourOfType<Button>());
			optionManager->AddButton(backButton->GetBehaviourOfType<Button>());
		}
		//Winning scene
		te::Scene& winningScene = te::SceneManagement::Get()->CreateScene("Winnnig");
		{
			te::GameObject* title = winningScene.CreateNewObject();
			title->GetTransform()->position = sf::Vector2f(960, 200);
			title->GetTransform()->scale = sf::Vector2f(20, 20);
			title->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Title.png", sf::Vector2f(0.5f, 0.5f), 1));

			te::GameObject* winText = winningScene.CreateNewObject();
			winText->GetTransform()->position = sf::Vector2f(960, 360);
			winText->GetTransform()->scale = sf::Vector2f(10, 10);
			winText->CreateNewBehaviour(std::make_unique<te::Text>("YOU WIN!", &_font, sf::Vector2f(0.5f, 0.5f), 1));

			te::GameObject* resartButton = winningScene.CreateNewObject();
			resartButton->GetTransform()->position = sf::Vector2f(960, 520);
			resartButton->GetTransform()->scale = sf::Vector2f(10, 10);
			resartButton->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Button.png", sf::Vector2f(0.5f, 0.5f), 1));
			resartButton->CreateNewBehaviour(std::make_unique<te::Text>("RESTART", &_font, sf::Vector2f(0.5f, 0.5f), 1));
			resartButton->CreateNewBehaviour(std::make_unique<Button>([ptr = te::SceneManagement::Get()]() { ptr->ChangeScene("Gameplay"); }));

			te::GameObject* mainMenuButton = winningScene.CreateNewObject();
			mainMenuButton->GetTransform()->position = sf::Vector2f(960, 660);
			mainMenuButton->GetTransform()->scale = sf::Vector2f(10, 10);
			mainMenuButton->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Button.png", sf::Vector2f(0.5f, 0.5f), 1));
			mainMenuButton->CreateNewBehaviour(std::make_unique<te::Text>("MAIN MENU", &_font, sf::Vector2f(0.5f, 0.5f), 1));
			mainMenuButton->CreateNewBehaviour(std::make_unique<Button>([ptr = te::SceneManagement::Get()]() { ptr->ChangeScene("Menu"); }));

			te::GameObject* exitButton = winningScene.CreateNewObject();
			exitButton->GetTransform()->position = sf::Vector2f(960, 900);
			exitButton->GetTransform()->scale = sf::Vector2f(10, 10);
			exitButton->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Button.png", sf::Vector2f(0.5f, 0.5f), 1));
			exitButton->CreateNewBehaviour(std::make_unique<te::Text>("EXIT", &_font, sf::Vector2f(0.5f, 0.5f), 1));
			exitButton->CreateNewBehaviour(std::make_unique<Button>([ptr = te::GraphicManager::Get()]() { ptr->GetWindow()->close(); }));

			te::GameObject* playerDecision = winningScene.CreateNewObject();
			playerDecision->GetTransform()->scale = sf::Vector2f(10, 10);
			playerDecision->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/PlayerDecision.png", sf::Vector2f(0.5f, 0.5f), 1));

			te::GameObject* optionManagerObject = winningScene.CreateNewObject();
			optionManagerObject->CreateNewBehaviour(std::make_unique<OptionManager>(playerDecision->GetTransform(), sf::Vector2f(0, 0)));
			OptionManager* optionManager = optionManagerObject->GetBehaviourOfType<OptionManager>();
			optionManager->AddButton(resartButton->GetBehaviourOfType<Button>());
			optionManager->AddButton(mainMenuButton->GetBehaviourOfType<Button>());
			optionManager->AddButton(exitButton->GetBehaviourOfType<Button>());
		}
		//Losing scene
		te::Scene& losingScene = te::SceneManagement::Get()->CreateScene("Losing");
		{
			te::GameObject* title = losingScene.CreateNewObject();
			title->GetTransform()->position = sf::Vector2f(960, 200);
			title->GetTransform()->scale = sf::Vector2f(20, 20);
			title->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Title.png", sf::Vector2f(0.5f, 0.5f), 1));

			te::GameObject* winText = losingScene.CreateNewObject();
			winText->GetTransform()->position = sf::Vector2f(960, 360);
			winText->GetTransform()->scale = sf::Vector2f(10, 10);
			winText->CreateNewBehaviour(std::make_unique<te::Text>("YOU WIN!", &_font, sf::Vector2f(0.5f, 0.5f), 1));

			te::GameObject* resartButton = losingScene.CreateNewObject();
			resartButton->GetTransform()->position = sf::Vector2f(960, 520);
			resartButton->GetTransform()->scale = sf::Vector2f(10, 10);
			resartButton->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Button.png", sf::Vector2f(0.5f, 0.5f), 1));
			resartButton->CreateNewBehaviour(std::make_unique<te::Text>("RESTART", &_font, sf::Vector2f(0.5f, 0.5f), 1));
			resartButton->CreateNewBehaviour(std::make_unique<Button>([ptr = te::SceneManagement::Get()]() { ptr->ChangeScene("Gameplay"); }));

			te::GameObject* mainMenuButton = losingScene.CreateNewObject();
			mainMenuButton->GetTransform()->position = sf::Vector2f(960, 660);
			mainMenuButton->GetTransform()->scale = sf::Vector2f(10, 10);
			mainMenuButton->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Button.png", sf::Vector2f(0.5f, 0.5f), 1));
			mainMenuButton->CreateNewBehaviour(std::make_unique<te::Text>("MAIN MENU", &_font, sf::Vector2f(0.5f, 0.5f), 1));
			mainMenuButton->CreateNewBehaviour(std::make_unique<Button>([ptr = te::SceneManagement::Get()]() { ptr->ChangeScene("Menu"); }));

			te::GameObject* exitButton = losingScene.CreateNewObject();
			exitButton->GetTransform()->position = sf::Vector2f(960, 900);
			exitButton->GetTransform()->scale = sf::Vector2f(10, 10);
			exitButton->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/Button.png", sf::Vector2f(0.5f, 0.5f), 1));
			exitButton->CreateNewBehaviour(std::make_unique<te::Text>("EXIT", &_font, sf::Vector2f(0.5f, 0.5f), 1));
			exitButton->CreateNewBehaviour(std::make_unique<Button>([ptr = te::GraphicManager::Get()]() { ptr->GetWindow()->close(); }));

			te::GameObject* playerDecision = losingScene.CreateNewObject();
			playerDecision->GetTransform()->scale = sf::Vector2f(10, 10);
			playerDecision->CreateNewBehaviour(std::make_unique<te::SpriteRenderer>("Images/PlayerDecision.png", sf::Vector2f(0.5f, 0.5f), 1));

			te::GameObject* optionManagerObject = losingScene.CreateNewObject();
			optionManagerObject->CreateNewBehaviour(std::make_unique<OptionManager>(playerDecision->GetTransform(), sf::Vector2f(0, 0)));
			OptionManager* optionManager = optionManagerObject->GetBehaviourOfType<OptionManager>();
			optionManager->AddButton(resartButton->GetBehaviourOfType<Button>());
			optionManager->AddButton(mainMenuButton->GetBehaviourOfType<Button>());
			optionManager->AddButton(exitButton->GetBehaviourOfType<Button>());
		}
	}
};