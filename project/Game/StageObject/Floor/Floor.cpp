#include "Floor.h"
#include <numbers>
#include "StageEditor/StageData/StageData.h"
#include "StageEditor/StageEditorHistory/StageEditorHistory.h"

/// @brief コンストラクタ
/// @param initData 
Floor::Floor() : StageObject()
{
	// タグ
	tag_ = StageObjectTag::Floor;
}

/// @brief デストラクタ
Floor::~Floor()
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
void Floor::Initialize(const InitData& initData)
{
	// nullptr
	assert(initData.collision != nullptr);

	// 位置
	worldTransform_->SetTranslate(initData.position);

	//　大きさ
	worldTransform_->SetScale(initData.scale);

	// ワールドトランスフォームを更新する
	worldTransform_->Update();

	// 衝突判定
	if (initData.collision)
	{
		collision_ = initData.collision;

		collision_->GetParam()->center = GetWorldPosition();
		collision_->GetParam()->radius = worldTransform_->GetScale();
	}
}

/// @brief 更新処理
void Floor::Update()
{
	// 基底クラスの更新処理
	StageObject::Update();

	if (collision_)
	{
		collision_->GetParam()->center = GetWorldPosition();
		collision_->GetParam()->radius = worldTransform_->GetScale();
	}
}

/// @brief 描画処理
void Floor::Draw()
{
	
}
