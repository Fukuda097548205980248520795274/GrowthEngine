#pragma once
#include "../Sound.h"
#include "Store/SoundStore/SoundData/BgmData/BgmData.h"

/// @brief BGM
class Bgm : public Engine::Sound
{
public:

	/// @brief コンストラクタ
	Bgm(const std::string& name, AudioHandle hAudio);

	/// @brief 再生
	void Play()const override;

	/// @brief 停止
	void Stop()const;

	/// @brief 再生されているかどうか
	/// @return 
	bool IsPlaying()const;

	/// @brief パラメータを取得する
	/// @return 
	Engine::BgmParam* GetParam() { return param_; }


private:

	/// @brief パラメータ
	Engine::BgmParam* param_ = nullptr;


private:

	/// @brief エンジンのインスタンス
	const GrowthEngine* engine_ = nullptr;

	/// @brief サウンドハンドル
	SoundHandle hSound_ = 0;
};

