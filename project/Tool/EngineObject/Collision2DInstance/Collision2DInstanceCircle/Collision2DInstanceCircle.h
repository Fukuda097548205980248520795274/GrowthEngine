#pragma once
#include "../BaseCollision2DInstance.h"

/// @brief 2D衝突円判定インスタンス
class Collision2DInstanceCircle : public Engine::BaseCollision2DInstance
{
public:

	/// @brief コンストラクタ
	/// @param param 
	Collision2DInstanceCircle(Engine::Collision2D::Circle* param);

	/// @brief パラメータを取得する
	/// @return 
	Engine::Collision2D::Circle* GetParam()const { return param_.get(); }


private:

	/// @brief パラメータ
	std::unique_ptr<Engine::Collision2D::Circle> param_ = nullptr;
};