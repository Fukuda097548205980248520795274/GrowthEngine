#pragma once
#include "../BaseGameCamera.h"

/// @brief 2Dゲームカメラ
class GameCamera2D : public Engine::BaseGameCamera
{
public:

	/// @brief コンストラクタ
	GameCamera2D(const std::string& name);

	/// @brief カメラを切り替える
	void Switch() override;

	/// @brief パラメータを取得する
	/// @return 
	Engine::Camera2DData::Param* GetParam()const { return param_; }


private:

	/// @brief パラメータ
	Engine::Camera2DData::Param* param_ = nullptr;

	// カメラハンドル
	Camera2DHandle hCamera_ = 0;
};

