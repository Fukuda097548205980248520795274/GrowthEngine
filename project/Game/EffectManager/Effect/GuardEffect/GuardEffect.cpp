#include "GuardEffect.h"

/// @brief 初期化
/// @param instanceModel 
/// @param position 
/// @param rotation 
void GuardEffect::Initialize(PrefabInstanceTube* instanceModel, const Vector3& position, const Vector3& rotation)
{
	// nullptrチェック
	assert(instanceModel);

	// 引数を受けとる
	instanceModel_ = instanceModel;
	instanceModel_->GetParam()->transform.translate = position;
	instanceModel_->GetParam()->transform.rotate = rotation;

	// サイズを設定
	instanceModel_->GetParam()->material.enableLighting = false;
	instanceModel_->GetParam()->material.color = Vector4(1.0f, 1.0f, 1.0f, 1.0f);
	instanceModel_->GetParam()->size.height = 0.0f;
	instanceModel_->GetParam()->size.radiusTop = 0.25f;
	instanceModel_->GetParam()->size.radiusBottom = 0.25f;
}

/// @brief 更新処理
void GuardEffect::Update()
{
	// 0.0f ~ 1.0f
	float t = 1.0f - (duration_ / startTime_);

	instanceModel_->GetParam()->size.radiusBottom = Lerp(0.1f, 0.5f, t);
	
	if (t >= 0.0f && t <= 0.5f)
	{
		float t2 = t / 0.5f;
		instanceModel_->GetParam()->size.radiusTop = Lerp(0.1f, 0.5f, t2);
	}

	// 基底クラスの更新
	Effect::Update();

	// 終了したらモデルを消す
	if (isFinished_)
	{
		instanceModel_->SetIsDelete(true);
		instanceModel_ = nullptr;
	}
}

/// @brief 描画処理
void GuardEffect::Draw()
{
	if (!instanceModel_)return;

	// 描画
	instanceModel_->Draw();
}