#pragma once
#include "../BaseRender3D.h"

/// @brief UV球
class Render3DUVSphere : public Engine::BaseRender3D
{
public:

	/// @brief コンストラクタ
	/// @param hModel
	/// @param name 
	Render3DUVSphere(const std::string& name);

	/// @brief 描画処理
	void Draw() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::Render3D::UVSphere::Param* GetParam() { return param_; }


private:

	/// @brief パラメータ
	Engine::Render3D::UVSphere::Param* param_ = nullptr;
};

