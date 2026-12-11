#pragma once
#include "../BaseLight.h"

/// @brief エンジン
class GrowthEngine;

/// @brief 平行光源
class LightDirectional : public Engine::BaseLight
{
public:

	/// @brief コンストラクタ
	/// @param name 
	LightDirectional(const std::string& name);

	/// @brief パラメータを取得する
	/// @return 
	Engine::Light::DirectionalLightParam* GetParam()const { return param_; }


private:

	/// @brief パラメータ
	Engine::Light::DirectionalLightParam* param_{};
};

