#pragma once
#include "../BaseRender3D.h"

/// @brief アニメーションモデル
class Render3DAnimationModel : public Engine::BaseRender3D
{
public:

	/// @brief コンストラクタ
	/// @param hModel 
	/// @param hAnimation 
	/// @param name 
	Render3DAnimationModel(ModelHandle hModel,AnimationHandle hAnimation, const std::string& name);

	/// @brief 描画処理
	void Draw() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::Render3D::AnimationModel::Param* GetParam() { return param_; }


private:

	/// @brief パラメータ
	Engine::Render3D::AnimationModel::Param* param_ = nullptr;
};

