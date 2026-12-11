#pragma once
#include "../BasePrefabBase.h"

/// @brief チューブプレハブインスタンス
class PrefabInstanceTube;

/// @brief チューブプレハブ
class PrefabBaseTube : public Engine::BasePrefabBase
{
public:

	/// @brief コンストラクタ
	/// @param hTexture 
	/// @param numInstance 
	/// @param name 
	PrefabBaseTube(TextureHandle hTexture, uint32_t numInstance, const std::string& name);

	/// @brief インスタンスを生成する
	[[nodiscard]]
	PrefabInstanceTube* CreateInstance();

	/// @brief 描画処理
	void Draw() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::Prefab3D::Tube::Base::Param* GetParam()const { return param_; }


private:

	// パラメータ
	Engine::Prefab3D::Tube::Base::Param* param_ = nullptr;


private:

	// 3Dプレハブブハンドル
	Prefab3DHandle handle_ = 0;
};

