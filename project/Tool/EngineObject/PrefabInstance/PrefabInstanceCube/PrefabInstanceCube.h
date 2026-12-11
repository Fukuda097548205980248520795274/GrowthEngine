#pragma once
#include "../BasePrefabInstance.h"

/// @brief 立方体プレハブインスタンス
class PrefabInstanceCube : public Engine::BasePrefabInstance
{
public:

	/// @brief コンストラクタ
	/// @param drawCall 
	PrefabInstanceCube(std::function<void(const Engine::Prefab3D::Cube::Instance::Param*)> drawCall,
		Engine::Prefab3D::Cube::Base::Param* param);

	/// @brief 描画処理
	void Draw() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::Prefab3D::Cube::Instance::Param* GetParam() { return &param_; }


private:

	/// @brief パラメータ
	Engine::Prefab3D::Cube::Instance::Param param_;

private:

	/// @brief 描画処理
	std::function<void(const Engine::Prefab3D::Cube::Instance::Param*)> drawCall_;
};

