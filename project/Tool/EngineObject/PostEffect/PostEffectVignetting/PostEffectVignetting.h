#pragma once
#include "../BasePostEffect.h"

/// @brief エンジン
class GrowthEngine;

/// @brief ヴィネット
class PostEffectVignetting : public Engine::BasePostEffect
{
public:

	/// @brief コンストラクタ
	/// @param name 名前
	PostEffectVignetting(const std::string& name);

	/// @brief 描画処理
	void Draw() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::PostEffect::Vignetting* GetParam()const { return param_; }


private:

	/// @brief パラメータ
	Engine::PostEffect::Vignetting* param_ = nullptr;
};

