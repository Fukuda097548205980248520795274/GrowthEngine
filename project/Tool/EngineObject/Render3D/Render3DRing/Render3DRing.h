#pragma once
#include "../BaseRender3D.h"

/// @brief リング
class Render3DRing : public Engine::BaseRender3D
{
public:

	/// @brief コンストラクタ
	/// @param hModel
	/// @param name 
	Render3DRing(const std::string& name);

	/// @brief 描画処理
	void Draw() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::Render3D::Ring::Param* GetParam() { return param_; }


private:

	/// @brief パラメータ
	Engine::Render3D::Ring::Param* param_ = nullptr;
};

