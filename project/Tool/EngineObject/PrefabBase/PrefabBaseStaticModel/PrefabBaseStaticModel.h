#pragma once
#include "../BasePrefabBase.h"

/// @brief 静的モデルプレハブインスタンス
class PrefabInstanceStaticModel;

/// @brief 静的モデルプレハブ
class PrefabBaseStaticModel : public Engine::BasePrefabBase
{
public:

	/// @brief コンストラクタ
	/// @param hModel モデルハンドル
	/// @param numInstance インスタンス数
	/// @param name 名前
	PrefabBaseStaticModel(ModelHandle hModel, uint32_t numInstance, const std::string& name);

	/// @brief インスタンスを生成する
	[[nodiscard]]
	PrefabInstanceStaticModel* CreateInstance();

	/// @brief 描画処理
	void Draw() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::Prefab3D::StaticModel::Base::Param* GetParam()const { return param_; }


private:

	// パラメータ
	Engine::Prefab3D::StaticModel::Base::Param* param_ = nullptr;


private:

	// プレハブプリミティブハンドル
	Prefab3DHandle handle_ = 0;
};

