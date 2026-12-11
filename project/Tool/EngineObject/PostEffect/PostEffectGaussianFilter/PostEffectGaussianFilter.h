#pragma once
#include "../BasePostEffect.h"

/// @brief ガウスブラー
class PostEffectGaussianFilter : public Engine::BasePostEffect
{
public:

	/// @brief コンストラクタ
	/// @param name 名前
	PostEffectGaussianFilter(const std::string& name);

	/// @brief 描画処理
	void Draw() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::PostEffect::GaussianFilter* GetParam()const { return param_; }


private:

	/// @brief パラメータ
	Engine::PostEffect::GaussianFilter* param_ = nullptr;
};

