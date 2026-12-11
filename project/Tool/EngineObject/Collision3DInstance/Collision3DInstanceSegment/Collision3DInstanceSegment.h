#pragma once
#include "../BaseCollision3DInstance.h"

/// @brief 3D衝突線分判定インスタンス
class Collision3DInstanceSegment : public Engine::BaseCollision3DInstance
{
public:

	/// @brief コンストラクタ
	/// @param param 
	Collision3DInstanceSegment(Engine::Collision3D::Segment* param);

	/// @brief パラメータを取得する
	/// @return 
	Engine::Collision3D::Segment* GetParam()const { return param_.get(); }


private:

	/// @brief パラメータ
	std::unique_ptr<Engine::Collision3D::Segment> param_ = nullptr;
};

