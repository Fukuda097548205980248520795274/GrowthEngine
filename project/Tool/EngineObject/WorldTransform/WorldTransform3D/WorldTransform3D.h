#pragma once
#include "Math/Vector/Vector3/Vector3.h"
#include "Math/Quaternion/Quaternion.h"
#include "Math/Matrix/Matrix4x4/Matrix4x4.h"

/// @brief ワールドトランスフォーム3D
class WorldTransform3D
{
public:

	WorldTransform3D() = default;
	~WorldTransform3D() = default;



	/// @brief 更新処理
	void Update();

	/// @brief 親を設定する
	/// @param parent 
	void SetParent(WorldTransform3D* parent) { parent_ = parent; }

	/// @brief 親を設定する
	/// @param parentMatrix 
	void SetParent(const Matrix4x4& parentMatrix);

	/// @brief ワールド行列を取得する
	/// @return 
	Matrix4x4 GetWorldMatrix()const { return worldMatrix_; }

	/// @brief クォータニオンを取得する
	/// @return 
	Quaternion GetQuaternion()const { return quaternion_; }

	/// @brief 回転を設定する
	/// @param quaternion 
	void SetRotate(const Quaternion& quaternion);

	/// @brief ワールド座標を取得する
	/// @return 
	Vector3 GetWorldPosition()const;

	/// @brief 拡縮を取得する
	/// @return 
	Vector3 GetScale()const { return scale_; }

	/// @brief 回転を取得する
	/// @return 
	Vector3 GetRotate()const { return rotate_; }

	/// @brief 位置を取得する
	/// @return 
	Vector3 GetTranslate()const { return translate_; }

	/// @brief 拡縮のポインタを取得する
	/// @return 
	Vector3* GetScalePtr() { return &scale_; }

	/// @brief 回転のポインタを取得する
	/// @return 
	Vector3* GetRotatePtr() { return &rotate_; }

	/// @brief 位置のポインタを取得する
	/// @return 
	Vector3* GetTranslatePtr() { return &translate_; }

	/// @brief 拡縮を設定する
	/// @param scale 
	void SetScale(const Vector3& scale) { scale_ = scale; }

	/// @brief 回転を設定する
	/// @param rotate 
	void SetRotate(const Vector3& rotate) { rotate_ = rotate; }

	/// @brief 位置を設定する
	/// @param translate 
	void SetTranslate(const Vector3& translate) { translate_ = translate; }


private:

	/// @brief 拡縮
	Vector3 scale_ = Vector3(1.0f, 1.0f, 1.0f);

	/// @brief 回転
	Vector3 rotate_ = Vector3(0.0f, 0.0f, 0.0f);

	/// @brief 位置
	Vector3 translate_ = Vector3(0.0f, 0.0f, 0.0f);


private:

	// ワールド行列
	Matrix4x4 worldMatrix_ = MakeIdentityMatrix4x4();

	// クォータニオン
	Quaternion quaternion_ = MakeIdentityQuaternion();

	// 親
	WorldTransform3D* parent_ = nullptr;


private:

	/// @brief 親がいるかどうか
	bool beParent_ = false;

	/// @brief 親の行列
	Matrix4x4 parentMatrix_ = MakeIdentityMatrix4x4();
};

