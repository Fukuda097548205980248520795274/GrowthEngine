#pragma once
#include "../BaseCollision3DInstance.h"

/// @brief 3D衝突OBB判定インスタンス
class Collision3DInstanceOBB : public Engine::BaseCollision3DInstance
{
public:

	/// @brief コンストラクタ
	/// @param param 
	Collision3DInstanceOBB(Engine::Collision3D::OBB* param);

	/// @brief パラメータを取得する
	/// @return 
	Engine::Collision3D::OBB* GetParam()const { return param_.get(); }


private:

	/// @brief パラメータ
	std::unique_ptr<Engine::Collision3D::OBB> param_ = nullptr;
};

