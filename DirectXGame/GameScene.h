#pragma once

#include <KamataEngine.h>

#include "Player.h"
#include "Ball.h"
#include "GameObject.h"

class GameScene {
public:
	GameScene() {
	
	};
	~GameScene() {
	
	};

	void Initialize();
	void Update();
	void Draw();

private:
	void CheckCollision();

	std::shared_ptr<KamataEngine::Camera> camera;

	KamataEngine::Vector3 cameraTranslation = {0.0f, 50.0, 0.0f};
	KamataEngine::Vector3 cameraRoation = {1.57f, 0.0, 0.0f};

	std::shared_ptr<Player> player_;
	std::shared_ptr<Ball> ball_;

	std::vector<std::shared_ptr<GameObject>> gameObjects;
	//std::shared_ptr<StageManager> stageManager;
};
