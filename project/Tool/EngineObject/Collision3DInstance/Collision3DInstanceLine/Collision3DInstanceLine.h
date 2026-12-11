#pragma once
#include "../BaseCollision3DInstance.h"

/// @brief 3D衝突直線判定インスタンス
class Collision3DInstanceLine : public Engine::BaseCollision3DInstance
{
public:

	/// @brief コンストラクタ
	/// @param param 
	Collision3DInstanceLine(Engine::Collision3D::Line* param);

	/// @brief パラメータを取得する
	/// @return 
	Engine::Collision3D::Line* GetParam()const { return param_.get(); }


private:

	/// @brief パラメータ
	std::unique_ptr<Engine::Collision3D::Line> param_ = nullptr;
};

