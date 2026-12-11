#pragma once
#include "../BasePostEffect.h"

//// @brief 2D影ぼかしポストエフェクト
class PostEffectBlurShadow2D : public Engine::BasePostEffect
{
public:

	/// @brief コンストラクタ
	/// @param name 名前
	PostEffectBlurShadow2D(const std::string& name);

	/// @brief 描画処理
	void Draw() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::PostEffect::BlurShadow2D* GetParam()const { return param_; }


private:

	/// @brief パラメータ
	Engine::PostEffect::BlurShadow2D* param_ = nullptr;
};

