#pragma once
#include "Handle/Handle.h"
#include <string>
#include "Data/ParticleData/ParticleData.h"

/// @brief エンジン
class GrowthEngine;

/// @brief 3Dパーティクル
class Particle3D;

/// @brief エミッター
class Emitter3D
{
public:

	/// @brief コンストラクタ
	/// @param particleName 
	/// @param emitterIndex 
	Emitter3D(const std::string& particleName);

	/// @brief コンストラクタ
	/// @param particle 
	Emitter3D(const Particle3D* particle);

	/// @brief 放出
	void Emit();

	/// @brief 停止
	void Stop();

	/// @brief パラメータを取得する
	/// @return 
	Engine::Particle3D::Emitter* GetParam()const { return param_; }


private:

	/// @brief パラメータ
	Engine::Particle3D::Emitter* param_ = nullptr;

	/// @brief エンジン
	const GrowthEngine* engine_ = nullptr;

	// パーティクル名
	std::string particleName_;

	// エミッターインデックス
	int32_t emitterIndex_ = 0;
};

