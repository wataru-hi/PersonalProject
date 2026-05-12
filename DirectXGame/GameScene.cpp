#include "GameScene.h"

using namespace KamataEngine;
using namespace MathUtility;

void GameScene::Initialize() {
	camera = std::make_unique<Camera>();
	camera->Initialize();

	camera->translation_ = cameraTranslation;
	camera->rotation_ = cameraRoation;

	player_ = std::make_shared<Player>();
	player_->Initialize();
	gameObjects.push_back(player_);

	player_->GetCamera(camera);

	ball_ = std::make_shared<Ball>();
	ball_->Initialize();
	gameObjects.push_back(ball_);

	/*stageManager = std::make_shared<StageManager>();
	stageManager->Initialize();*/
}

void GameScene::Update() {
	for (const std::shared_ptr<GameObject>& object : gameObjects) {
		object->Update();
	}

	CheckCollision();
	/*stageManager->Update(ball_.get());*/

#ifdef _DEBUG
	ImGui::Begin("camera");
	ImGui::DragFloat3("cameraRot", &camera->rotation_.x, 0.01f);
	ImGui::DragFloat3("cameraPos", &camera->translation_.x, 0.01f);
	ImGui::End();
#endif // _DEBUG

	camera->UpdateMatrix();
}

void GameScene::Draw() {
	//stageManager->Draw(*camera);
	
	for (const std::shared_ptr<GameObject>& object : gameObjects) {
		object->Draw(*camera);
	}
	
}

void GameScene::CheckCollision() {
	if(player_->GetPlayerState() == Player::ActionState::Kick){
		Vector3 ballPos = ball_->GetTranslation();
		Vector3 playerPos = player_->GetTranslation();

		float radiusA = player_->GetRadius().x;
		float radiusB = ball_->GetRadius().x;

		float diffX = ballPos.x - playerPos.x;
		float diffY = ballPos.z - playerPos.z;

		float distance = std::sqrt(diffX * diffX + diffY * diffY);

		float sumRadius = radiusA + radiusB;
		if (distance < sumRadius) {
			Vector3 diff = ballPos - playerPos;
			diff.y = 0.0f;

			diff = MathUtility::Normalize(diff);
			ball_->OnCollision(diff);
		}
	}
}



