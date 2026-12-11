#pragma once
#include "../BaseInput.h"

/// @brief ゲームパッド左スティック入力
class InputGamepadLeftStick : public Engine::BaseInput
{
public:

	/// @brief コンストラクタ
	/// @param name 
	/// @param inputState 
	/// @param controller 
	/// @param direction 
	/// @param dot 
	InputGamepadLeftStick(const std::string& name, InputState inputState, DWORD controller, const Vector2& direction, float dot);

	/// @brief パラメータを取得する
	/// @return 
	Engine::InputData::GamepadStickParam* GetParam()const { return param_; }


private:

	/// @brief パラメータ
	Engine::InputData::GamepadStickParam* param_ = nullptr;
};

