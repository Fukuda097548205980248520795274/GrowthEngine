#pragma once
#include "../BaseCollision3DInstance.h"

/// @brief 3D衝突半直線判定インスタンス
class Collision3DInstanceRay : public Engine::BaseCollision3DInstance
{
public:

	/// @brief コンストラクタ
	/// @param param 
	Collision3DInstanceRay(Engine::Collision3D::Ray* param);

	/// @brief パラメータを取得する
	/// @return 
	Engine::Collision3D::Ray* GetParam()const { return param_.get(); }


private:

	/// @brief パラメータ
	std::unique_ptr<Engine::Collision3D::Ray> param_ = nullptr;
};

