#pragma once
#include "../BaseRender3D.h"

/// @brief 静的モデル
class Render3DStaticModel : public Engine::BaseRender3D
{
public:

	/// @brief コンストラクタ
	/// @param hModel
	/// @param name 
	Render3DStaticModel(ModelHandle hModel, const std::string& name);

	/// @brief 描画処理
	void Draw() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::Render3D::StaticModel::Param* GetParam() { return param_; }


private:

	/// @brief パラメータ
	Engine::Render3D::StaticModel::Param* param_ = nullptr;
};

