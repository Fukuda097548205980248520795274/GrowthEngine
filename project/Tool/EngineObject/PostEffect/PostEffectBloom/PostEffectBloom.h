#pragma once
#include "../BasePostEffect.h"

/// @brief ブルーム
class PostEffectBloom : public Engine::BasePostEffect
{
public:

	/// @brief コンストラクタ
	/// @param name 名前
	PostEffectBloom(const std::string& name);

	/// @brief 描画処理
	void Draw() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::PostEffect::Bloom* GetParam()const { return param_; }


private:

	/// @brief パラメータ
	Engine::PostEffect::Bloom* param_ = nullptr;
};

