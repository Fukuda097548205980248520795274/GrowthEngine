#pragma once
#include "../BasePrefabBase.h"

/// @brief 立方体プレハブインスタンス
class PrefabInstanceCube;

/// @brief 立方体プレハブ
class PrefabBaseCube : public Engine::BasePrefabBase
{
public:

	/// @brief コンストラクタ
	/// @param hTexture 
	/// @param numInstance 
	/// @param name 
	PrefabBaseCube(TextureHandle hTexture, uint32_t numInstance, const std::string& name);

	/// @brief インスタンスを生成する
	[[nodiscard]]
	PrefabInstanceCube* CreateInstance();

	/// @brief 描画処理
	void Draw() override;


	/// @brief パラメータを取得する
	/// @return 
	Engine::Prefab3D::Cube::Base::Param* GetParam()const { return param_; }


private:

	// パラメータ
	Engine::Prefab3D::Cube::Base::Param* param_ = nullptr;


private:

	// 3Dプレハブブハンドル
	Prefab3DHandle handle_ = 0;
};

