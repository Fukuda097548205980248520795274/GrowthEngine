#include "CameraGuard.h"
#include <numbers>
#include "StageEditor/StageData/StageData.h"
#include "StageEditor/StageEditorHistory/StageEditorHistory.h"

/// @brief コンストラクタ
/// @param initData 
CameraGuard::CameraGuard() : StageObject()
{
	// タグ
	tag_ = StageObjectTag::CameraGuard;
}

/// @brief デストラクタ
CameraGuard::~CameraGuard()
{
	// 衝突判定の削除
	if (collision_)
	{
		collision_->Delete();
		collision_ = nullptr;
	}
}

/// @brief 初期化
/// @param initData 
void CameraGuard::Initialize(const InitData& initData)
{
	// nullptr
	assert(initData.collision != nullptr);

	// 位置
	worldTransform_->SetTranslate(initData.position);

	// 回転
	worldTransform_->SetRotate(Vector3(0.0f, initData.rotateY, 0.0f));

	//　大きさ
	worldTransform_->SetScale(initData.scale);

	// ワールドトランスフォームを更新する
	worldTransform_->Update();


	// 衝突判定
	if (initData.collision)
	{
		collision_ = initData.collision;

		// 回転行列を作成する
		Quaternion rotation = worldTransform_->GetQuaternion();
		Matrix4x4 rotate = Make3DRotateMatrix4x4(rotation);

		// 衝突判定のパラメータを更新
		collision_->GetParam()->center = GetWorldPosition();
		collision_->GetParam()->radius = worldTransform_->GetScale();
		collision_->GetParam()->oriented[0] = Vector3(rotate.m[0][0], rotate.m[0][1], rotate.m[0][2]);
		collision_->GetParam()->oriented[1] = Vector3(rotate.m[1][0], rotate.m[1][1], rotate.m[1][2]);
		collision_->GetParam()->oriented[2] = Vector3(rotate.m[2][0], rotate.m[2][1], rotate.m[2][2]);
	}
}

/// @brief 更新処理
void CameraGuard::Update()
{
	// 基底クラスの更新処理
	StageObject::Update();

	// 衝突判定のパラメータを更新
	if (collision_)
	{
		// 回転行列を作成する
		Quaternion rotation = worldTransform_->GetQuaternion();
		Matrix4x4 rotate = Make3DRotateMatrix4x4(rotation);


		collision_->GetParam()->center = GetWorldPosition();
		collision_->GetParam()->radius = worldTransform_->GetScale();
		collision_->GetParam()->oriented[0] = Vector3(rotate.m[0][0], rotate.m[0][1], rotate.m[0][2]);
		collision_->GetParam()->oriented[1] = Vector3(rotate.m[1][0], rotate.m[1][1], rotate.m[1][2]);
		collision_->GetParam()->oriented[2] = Vector3(rotate.m[2][0], rotate.m[2][1], rotate.m[2][2]);
	}
}
