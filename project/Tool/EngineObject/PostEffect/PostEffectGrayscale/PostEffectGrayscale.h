#pragma once
#include "../BasePostEffect.h"

/// @brief エンジン
class GrowthEngine;

/// @brief グレースケール
class PostEffectGrayscale : public Engine::BasePostEffect
{
public:

	/// @brief コンストラクタ
	/// @param name 名前
	PostEffectGrayscale(const std::string& name);

	/// @brief 描画処理
	void Draw() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::PostEffect::Grayscale* GetParam()const { return param_; }


private:

	/// @brief パラメータ
	Engine::PostEffect::Grayscale* param_ = nullptr;
};

