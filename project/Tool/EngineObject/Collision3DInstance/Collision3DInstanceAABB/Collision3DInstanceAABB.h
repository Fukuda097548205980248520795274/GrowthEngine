#pragma once
#include "../BaseCollision3DInstance.h"

/// @brief 3D衝突AABB判定インスタンス
class Collision3DInstanceAABB : public Engine::BaseCollision3DInstance
{
public:

	/// @brief コンストラクタ
	/// @param param 
	Collision3DInstanceAABB(Engine::Collision3D::AABB* param);

	/// @brief パラメータを取得する
	/// @return 
	Engine::Collision3D::AABB* GetParam()const { return param_.get(); }


private:

	/// @brief パラメータ
	std::unique_ptr<Engine::Collision3D::AABB> param_ = nullptr;
};