#pragma once
#include <KamataEngine.h>

#include "GameObject.h"

// 外部ファイル化はせず、ヘッダの構造体で一括管理する
struct PlayerTuningParam {
	float actionCoolTime = 1.0f;
	float kickTime = 0.5f;
	float rotSpeed = 1.0f;
};

class Player : public GameObject{
public:
	enum class ActionState { 
		Normal, 
		Kick, 
		Wait 
	};

	Player() {
	
	};
	~Player() = default;

	void Initialize();
	void Update() override;

	ActionState GetPlayerState() { return state; }

	float GetTarget() { return diffAngle; }

	void GetCamera(std::weak_ptr<KamataEngine::Camera> camera) { camera_ = camera; }

private:
	void SetBodyDirection();

	void UpdatePlayerRotation();

	void NormalKick();

	void DrawImgui();
	void CheckKey();

	KamataEngine::Vector3 playerScale = { 2.0f, 2.0f, 2.0f};

	KamataEngine::Vector2 mousePos;

	PlayerTuningParam time;

	float ActionCoolTimer;
	//static inline const float ActionCoolTime = 1.0f;
	
	float KickActionTimer;
	//static inline const float KickActionTime = 0.5f;
	
	ActionState state;

	float diffAngle;
	//float rotationSpeed = 1.0f;
	float targetRadian;

	std::weak_ptr<KamataEngine::Camera> camera_;

	bool upKey;
	bool downKey;
	bool leftKey;
	bool rightKey;
	bool kickKey;
};
