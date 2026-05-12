#pragma once
#include "StageObject.h"
#include "KamataEngine.h"


#include <algorithm>

class WallObject : public StageObject {
public:
	// size: 矩形の中心から端までの長さ (HalfSize)
	WallObject(Vector3 size) : size_(size) { type = ColliderType::Wall; }

	CollisionInfo CheckCollision(const Vector3& ballPos, float ballRadius) override {
		CollisionInfo result = {
		    false, {0, 0, 0}
        };

		Vector3 wallPos = worldtransform.translation_;

		// 1. 壁の範囲内でボールに最も近い点を計算
		float cx = std::clamp(ballPos.x, wallPos.x - size_.x, wallPos.x + size_.x);
		float cz = std::clamp(ballPos.z, wallPos.z - size_.z, wallPos.z + size_.z);

		// 2. その点とボールの中心の距離
		float dx = ballPos.x - cx;
		float dz = ballPos.z - cz;
		float distSq = dx * dx + dz * dz;

		// 3. 半径以内なら衝突
		if (distSq < (ballRadius * ballRadius)) {
			result.isHit = true;
			float dist = std::sqrt(distSq);
			if (dist > 0.0001f) {
				result.normal = {dx / dist, 0.0f, dz / dist};
			} else {
				// 完全に重なった場合は真上に跳ね返す等の安全策
				result.normal = {0, 0, -1};
			}
		}
		return result;
	}

private:
	Vector3 size_;
};