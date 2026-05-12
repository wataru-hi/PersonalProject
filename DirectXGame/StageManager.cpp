#include "StageManager.h"
#include <algorithm> 
using namespace MathUtility;

void StageManager::Initialize() {
	// --- ステージ構造の定義 ---

	// 1. ゴールの追加 (奥側)
	// position, size, forward(進入方向)
	//AddGoal({0.0f, 0.0f, 18.0f}, {4.0f, 1.0f, 1.0f}, {0.0f, 0.0f, -1.0f});

	// 2. ゴール裏の角（円形の壁）を追加
	// center, radius
	//AddCircleWall({-30.0f, 0.0f, 18.0f}, 5.0f);
	//AddCircleWall({30.0f, 0.0f, 18.0f}, 5.0f);

	// その他、外周の壁などを追加...
	AddWall({10.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 20.0f});
}

void StageManager::Update(Ball* ball) {
	if (!ball)
		return;

	Vector3 bPos = ball->GetPos();
	Vector3 bVel = ball->GetVelocity();
	float bRad = ball->GetSize();

	for (auto& obj : objects_) {
		// 各オブジェクトの判定を呼ぶ
		CollisionInfo info = obj->CheckCollision(bPos, bRad);

		if (info.isHit) {
			// --- 1. 押し戻し計算 (Correct Position) ---
			// 最接近点（Closest Point）を再計算
			Vector3 wallPos = obj->GetWorldTransform().translation_;
			Vector3 size = obj->GetSize();

			float cx = std::clamp(bPos.x, wallPos.x - size.x, wallPos.x + size.x);
			float cz = std::clamp(bPos.z, wallPos.z - size.z, wallPos.z + size.z);

			// ボール中心から最接近点へのベクトル
			float dx = bPos.x - cx;
			float dz = bPos.z - cz;
			float distance = std::sqrt(dx * dx + dz * dz);

			// めり込んでいる距離 (半径 - 実際の距離)
			float overlap = bRad - distance;

			if (overlap > 0) {
				// 法線方向にめり込み分だけ押し戻す
				bPos.x += info.normal.x * overlap;
				bPos.z += info.normal.z * overlap;
				ball->SetPos(bPos);
			}

			// --- 2. 反射処理 (Reflection) ---
			// ゴール判定などの特殊処理をここに入れる
			if (obj->type == ColliderType::Goal) {
				// (前述のゴール判定ロジック...)
			}

			ball->OnCollision(info.normal);
		}
	}
}

void StageManager::Draw(const Camera& camera) {
	for (auto& obj : objects_) {
		obj->Draw(camera); // 各オブジェクトが持つモデルを描画
	}
}

void StageManager::AddWall(Vector3 pos, Vector3 size) {
	auto newWall = std::make_unique<WallObject>();
	// モデルの初期化 (座標、回転0、スケールは判定サイズに合わせる)
	newWall->Initialize(pos, 0.0f, size);
	objects_.push_back(std::move(newWall));
}

//void StageManager::AddCircleWall(const Vector3& center, float radius) {
//	objects_
//}

CollisionInfo StageManager::CheckCollisionGoal(const Vector3& ballPos, float ballRadius, 
    const Vector3& goalPos, const Vector3& goalSize) {

		CollisionInfo result = {
		    false, {0, 0, 0}
        };

		// 1. 矩形の範囲内での「ボールに最も近い点(Clamped Point)」を探す
		// goalSize.x, goalSize.z は矩形の「幅の半分」と「奥行きの半分」とします
		float closestX = std::clamp(ballPos.x, goalPos.x - goalSize.x, goalPos.x + goalSize.x);
		float closestZ = std::clamp(ballPos.z, goalPos.z - goalSize.z, goalPos.z + goalSize.z);

		// 2. 最も近い点とボールの中心の距離を計算
		float diffX = ballPos.x - closestX;
		float diffZ = ballPos.z - closestZ;
		float distanceSq = diffX * diffX + diffZ * diffZ;

		// 3. 距離が半径の二乗以下なら衝突
		if (distanceSq < (ballRadius * ballRadius)) {
			result.isHit = true;

			// 法線の計算（ボールがどの方向に押し返されるべきか）
			float distance = std::sqrt(distanceSq);
			if (distance != 0) {
				result.normal = {diffX / distance, 0, diffZ / distance};
			} else {
				// ボールの中心が完全に矩形内に入った場合の安全策（ゴールの正面を向く）
				result.normal = {0, 0, -1};
			}
		}

		return result;
	}
