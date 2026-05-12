#include "Player.h"
using namespace KamataEngine;
using namespace MathUtility;

void Player::Initialize() {
	GameObject::Initialize("player");

	worldTransform.scale_ = playerScale;

	state = ActionState::Normal;
}

void Player::Update() {

	CheckKey();
	velocity_ = Vector3Zero();

	// --- 1. キー入力による移動速度の設定（X-Z平面） ---
	if (upKey) {
		velocity_.z = moveSpeed;
	}
	if (downKey) {
		velocity_.z = -moveSpeed;
	}
	if (leftKey) {
		velocity_.x = -moveSpeed;
	}
	if (rightKey) {
		velocity_.x = moveSpeed;
	}

	//SetBodyDirection();
	UpdatePlayerRotation();
	NormalKick();

	GameObject::Update();

#ifdef _DEBUG
	DrawImgui();
	
	if (state == ActionState::Normal)
		ImGui::Text("Normal");

	if (state == ActionState::Kick)
		ImGui::Text("Kick");

	if (state == ActionState::Wait)
	ImGui::Text("Wait");
	ImGui::DragFloat("kickActionTime", &KickActionTimer, 0.001f);
	ImGui::DragFloat("ActionCoolTime", &ActionCoolTimer, 0.001f);

	
	ImGui::End();
#endif
}

void Player::SetBodyDirection() {
	

	if (velocity_.x != 0.0f || velocity_.z != 0.0f) {

		targetRadian = atan2f(velocity_.x, velocity_.z);

		diffAngle = targetRadian - worldTransform.rotation_.y;

		if (diffAngle > PI) {
			diffAngle -= TWO_PI;
		} else if (diffAngle < -PI) {
			diffAngle += TWO_PI;
		}

		worldTransform.rotation_.y += diffAngle * time.rotSpeed;
	}
}


void Player::UpdatePlayerRotation() {
	std::shared_ptr<KamataEngine::Camera> camera = camera_.lock();

	if (!camera)
		return;

	Vector3 worldPos = ScreenToWorld(Input::GetInstance()->GetMousePosition(), camera->matView, camera->matProjection, WinApp::kWindowWidth, WinApp::kWindowHeight);
	
	float dx = worldPos.x - worldTransform.translation_.x;
	float dz = worldPos.z - worldTransform.translation_.z;

	worldTransform.rotation_.y = atan2f(dx, dz);
}

void Player::NormalKick() { 
	if (ActionCoolTimer <= 0.0f && kickKey) {
		state = ActionState::Kick;
		ActionCoolTimer = time.actionCoolTime;
		KickActionTimer = time.kickTime;
	}

	if (ActionCoolTimer > 0.0f) {
		ActionCoolTimer -= flameTime;
	}

	if (KickActionTimer > 0.0f) {
		KickActionTimer -= flameTime;
	}

	if (state == ActionState::Kick && KickActionTimer < 0.0f) {
		state = ActionState::Wait;
	}
	
	if (state == ActionState::Wait && ActionCoolTimer < 0.0f) {
		state = ActionState::Normal;
	}
}

void Player::DrawImgui() {
	ImGui::Begin("player");
	GameObject::DrawImguiContent();
	ImGui::Separator();
	// ImGui::DragFloat("rad_a", &angleRad, 0.01f);
	
}

void Player::CheckKey() {
	upKey = Input::GetInstance()->PushKey(DIK_W) || Input::GetInstance()->PushKey(DIK_UP);
	downKey = Input::GetInstance()->PushKey(DIK_S) || Input::GetInstance()->PushKey(DIK_DOWN);
	leftKey = Input::GetInstance()->PushKey(DIK_A) || Input::GetInstance()->PushKey(DIK_LEFT);
	rightKey = Input::GetInstance()->PushKey(DIK_D) || Input::GetInstance()->PushKey(DIK_RIGHT);
	kickKey= Input::GetInstance()->PushKey(DIK_SPACE) || Input::GetInstance()->PushKey(DIK_Q);
}