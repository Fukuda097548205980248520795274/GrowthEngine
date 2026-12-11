#pragma once
#include "../BaseCollision3DInstance.h"

/// @brief 3D衝突球判定インスタンス
class Collision3DInstanceSphere : public Engine::BaseCollision3DInstance
{
public:

	/// @brief コンストラクタ
	/// @param param 
	Collision3DInstanceSphere(Engine::Collision3D::Sphere* param);

	/// @brief パラメータを取得する
	/// @return 
	Engine::Collision3D::Sphere* GetParam()const { return param_.get(); }


private:

	/// @brief パラメータ
	std::unique_ptr<Engine::Collision3D::Sphere> param_ = nullptr;
};

