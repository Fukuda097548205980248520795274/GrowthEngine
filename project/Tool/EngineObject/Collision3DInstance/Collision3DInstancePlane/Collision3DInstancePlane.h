#pragma once
#include "../BaseCollision3DInstance.h"

/// @brief 3D衝突平面判定インスタンス
class Collision3DInstancePlane : public Engine::BaseCollision3DInstance
{
public:

	/// @brief コンストラクタ
	/// @param param 
	Collision3DInstancePlane(Engine::Collision3D::Plane* param);

	/// @brief パラメータを取得する
	/// @return 
	Engine::Collision3D::Plane* GetParam()const { return param_.get(); }


private:

	/// @brief パラメータ
	std::unique_ptr<Engine::Collision3D::Plane> param_ = nullptr;
};

