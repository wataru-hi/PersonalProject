#pragma once
#include <KamataEngine.h>

using namespace KamataEngine;
using namespace MathUtility;

enum class ColliderType { Wall, Goal, CircleWall };

struct CollisionInfo {
	bool isHit;
	KamataEngine::Vector3 normal; // 跳ね返る方向（法線）
};

class StageObject {
public:
	virtual ~StageObject() = default;
	void Initialize(Vector3 pos, float rad, Vector3 sca) {
		model = std::unique_ptr<Model>(Model::CreateFromOBJ("cube"));
		worldtransform.Initialize();
		worldtransform.translation_ = pos;
		worldtransform.matWorld_ = MakeRotateYMatrix(rad);
		worldtransform.scale_ = sca;

		worldtransform.Updatematrix();
	}

	void Draw(const Camera& camera) { 
		model->Draw(worldtransform, camera);
	}
	virtual CollisionInfo CheckCollision(const KamataEngine::Vector3& ballPos, float ballRadius) = 0;
	ColliderType type;

	const Vector3& GetSize() const { return worldtransform.scale_; }

	const KamataEngine::WorldTransform& GetWorldTransform() const { return worldtransform; }

protected:
	std::unique_ptr<Model> model;
	WorldTransform worldtransform;

	
};
