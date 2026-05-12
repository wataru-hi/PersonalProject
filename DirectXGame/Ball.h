#pragma once

#include <KamataEngine.h>

#include "GameObject.h"

//class Player;

class Ball : public GameObject {
public:
	Ball() {

	};
	~Ball() {}

	void Initialize();
	void Update() override;

	void OnCollision(KamataEngine::Vector3 refDir);
	
	const KamataEngine::WorldTransform& GetWorldTransform() const { return worldTransform; }

	// 座標だけをサッと取りたい時用のヘルパー
	const KamataEngine::Vector3& GetPos() const { return worldTransform.translation_; }

	const KamataEngine::Vector3& GetVelocity() const { return velocity_; }
	const float& GetSize() const { return collisionDistance; }

	// 押し戻し処理などで座標を書き換えたい場合
	void SetPos(const KamataEngine::Vector3& pos) { worldTransform.translation_ = pos; }

private:
	void DrawImgui();
	//Player* player_;

	const float moveSpeed = 0.3f;
	const float collisionDistance = 1.0f; // 衝突判定の距離
	float reflectionForce = 0.3f;         // プレイヤー衝突時の反射の強さ
	float distance = 0.3f;

	const KamataEngine::Vector2 boundary = {35.2f, 19.2f};
};
