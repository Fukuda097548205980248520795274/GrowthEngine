#pragma once
#include "Handle/Handle.h"
#include "Data/CameraData/CameraData.h"
#include <string>

/// @brief エンジン
class GrowthEngine;

/// @brief 3Dメインカメラ
class MainCamera3D
{
public:

	/// @brief コンストラクタ
	/// @param name 
	MainCamera3D(const std::string& name);

	/// @brief 向きを取得する
	/// @return 
	Vector3 GetDirection() const;

	/// @brief 切り替え
	void Switch();

	/// @brief パラメータを取得する
	/// @return 
	Engine::Camera3DData::Param* GetParam()const { return param_; }


private:

	/// @brief パラメータ
	Engine::Camera3DData::Param* param_ = nullptr;


private:

	/// @brief エンジン
	GrowthEngine* engine_ = nullptr;

	/// @brief ハンドル
	Camera3DHandle handle_ = 0;

	/// @brief 名前
	std::string name_{};
};

