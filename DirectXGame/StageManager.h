#pragma once
#include <KamataEngine.h>
#include <memory>
#include <vector>

#include "StageObject.h"
#include "WallObject.h"
#include "Ball.h"

using namespace KamataEngine;

class StageManager {
public:
	void Initialize();
	void Update(Ball* ball);// ボールを渡して判定させる
	void Draw(const Camera& camera);
	void AddWall(Vector3 pos, Vector3 size); // 直線の壁
	//void AddGoal(const Vector3& pos, const Vector3& normal); // ゴール
	//void AddCircleWall(const Vector3& center, float radius); // 円形の壁

	CollisionInfo CheckCollisionGoal(
		const Vector3& ballPos, float ballRadius,
		const Vector3& goalPos, const Vector3& goalSize);

private:
	std::vector<std::unique_ptr<StageObject>> objects_;
};