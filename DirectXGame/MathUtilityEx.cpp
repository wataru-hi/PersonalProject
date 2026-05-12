#include "KamataEngine.h"

using namespace KamataEngine;
using namespace MathUtility;
Matrix4x4 MathUtility::MakeAffineMatrix(const Vector3& scale, const Vector3& rotate, const Vector3& translate) {
	Matrix4x4 rotateXMatrix = MakeRotateXMatrix(rotate.x);
	Matrix4x4 rotateYMatrix = MakeRotateYMatrix(rotate.y);
	Matrix4x4 rotateZMatrix = MakeRotateZMatrix(rotate.z);
	Matrix4x4 rotateXYZMatrix = rotateXMatrix * rotateYMatrix * rotateZMatrix;
	Matrix4x4 scaleMatrix = MakeScaleMatrix(scale);
	Matrix4x4 translateMatrix = MakeTranslateMatrix(translate);

	Matrix4x4 ret = scaleMatrix * rotateXYZMatrix * translateMatrix;

	return ret;
}

//float MathUtility::Length(const Vector3& vec) {
//	return std::sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
//}


Vector3 MathUtility::Normalize(const Vector3& vec) {
	float len = Length(vec);
	if (len == 0.0f) {
		return Vector3{0.0f, 0.0f, 0.0f}; // 長さが0の場合はゼロベクトルを返す
	}
	return Vector3{vec.x / len, vec.y / len, vec.z / len};
}

// マウス座標をワールド空間のグラウンド平面に投影する
Vector3 MathUtility::ScreenToWorld(Vector2 mousePos, const Matrix4x4& view, const Matrix4x4& proj, float screenW, float screenH) {
	// NDC座標に変換
	float ndcX = (2.0f * mousePos.x / screenW) - 1.0f;
	float ndcY = 1.0f - (2.0f * mousePos.y / screenH);

	// 近面・遠面のレイ
	Vector3 rayNear = {ndcX, ndcY, 0.0f};
	Vector3 rayFar = {ndcX, ndcY, 1.0f};

	// View * Proj の逆行列
	Matrix4x4 invVP = Inverse(view * proj);

	// ワールド空間に変換
	rayNear = TransformCoord(rayNear, invVP);
	rayFar = TransformCoord(rayFar, invVP);

	// Y=0 の地面とレイの交点
	Vector3 dir = Normalize(rayFar - rayNear);
	float t = -rayNear.y / dir.y;
	return rayNear + dir * t;
}
