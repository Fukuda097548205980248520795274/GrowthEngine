#pragma once
#include "../BasePostEffect.h"

/// @brief ホワイトノイズ
class PostEffectWhiteNoise : public Engine::BasePostEffect
{
public:

	/// @brief コンストラクタ
	/// @param name 名前
	PostEffectWhiteNoise(const std::string& name);

	/// @brief 描画処理
	void Draw() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::PostEffect::WhiteNoise* GetParam()const { return param_; }


private:

	/// @brief パラメータ
	Engine::PostEffect::WhiteNoise* param_ = nullptr;
};

