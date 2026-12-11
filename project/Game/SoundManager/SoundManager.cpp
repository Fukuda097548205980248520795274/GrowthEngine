#include "SoundManager.h"

// インスタンスの初期化
std::unique_ptr<SoundManager> SoundManager::sInstance_ = nullptr;

/// @brief インスタンスを取得する
/// @return 
SoundManager* SoundManager::GetInstance()
{
	if (sInstance_ == nullptr)
	{
		sInstance_ = std::make_unique<SoundManager>(PassKey{});
		sInstance_->Initialize();
	}

	return sInstance_.get();
}

/// @brief 初期化
void SoundManager::Initialize()
{
	// エンジンのインスタンスを取得する
	engine_ = GrowthEngine::GetInstance();

	tutorialRoadBgm_ = std::make_unique<Bgm>("TutorialRoadBgm", engine_->LoadAudio("./Assets/Sounds/bgm/tutorial_road.mp3"));
	tutorialRoadBgm_->GetParam()->enableLoop = true; // ループを有効化する

	tutorialBossBgm_ = std::make_unique<Bgm>("TutorialBossBgm", engine_->LoadAudio("./Assets/Sounds/bgm/tutorial_boss.mp3"));
	tutorialBossBgm_->GetParam()->enableLoop = true; // ループを有効化する

	// 受け流しのSE
	seDeflect_ = std::make_unique<Se>("Deflect", engine_->LoadAudio("./Assets/Sounds/se/deflect.mp3"));

	// 弾きのSE
	seRepel_ = std::make_unique<Se>("Repel", engine_->LoadAudio("./Assets/Sounds/se/repel.mp3"));

	// ガードのSE
	seGuard_ = std::make_unique<Se>("Guard", engine_->LoadAudio("./Assets/Sounds/se/guard.mp3"));

	// 回避のSE
	seAvoid_ = std::make_unique<Se>("Avoid", engine_->LoadAudio("./Assets/Sounds/se/avoid.mp3"));

	// 軽ダメージのSE
	seLightDamage_ = std::make_unique<Se>("LightDamage", engine_->LoadAudio("./Assets/Sounds/se/lightDamage.mp3"));

	// 重ダメージのSE
	seHeavyDamage_ = std::make_unique<Se>("HeavyDamage", engine_->LoadAudio("./Assets/Sounds/se/heavyDamage.mp3"));

	// ガードブレイクのSE
	seGuardBreak_ = std::make_unique<Se>("GuardBreak", engine_->LoadAudio("./Assets/Sounds/se/guardBreak.mp3"));

	// 着地のSE
	seLanding_ = std::make_unique<Se>("Landing", engine_->LoadAudio("./Assets/Sounds/se/landing.mp3"));

	// 武器の着地のSE
	seLandingWeapon_ = std::make_unique<Se>("LandingWeapon", engine_->LoadAudio("./Assets/Sounds/se/landingWeapon.mp3"));

	// ダウン中着地のSE
	seDownLanding_ = std::make_unique<Se>("DownLanding", engine_->LoadAudio("./Assets/Sounds/se/downLanding.mp3"));

	// レイジモード開始のSE
	seRageModeStart_ = std::make_unique<Se>("RageModeStart", engine_->LoadAudio("./Assets/Sounds/se/rageModeStart.mp3"));

	// レイジモード終了のSE
	seRageModeEnd_ = std::make_unique<Se>("RageModeEnd", engine_->LoadAudio("./Assets/Sounds/se/rageModeEnd.mp3"));

	// 軽攻撃のSE
	seLightAttack_ = std::make_unique<Se>("LightAttack", engine_->LoadAudio("./Assets/Sounds/se/lightAttack.mp3"));
	seLightAttack_->GetParam()->volume = 0.25f; // 音量を調整する

	// 重攻撃のSE
	seHeavyAttack_ = std::make_unique<Se>("HeavyAttack", engine_->LoadAudio("./Assets/Sounds/se/heavyAttack.mp3"));
	seHeavyAttack_->GetParam()->volume = 0.25f; // 音量を調整する

	// 掴みのSE
	seGrab_ = std::make_unique<Se>("Grab", engine_->LoadAudio("./Assets/Sounds/se/grab.mp3"));

	// クリティカルダメージのSE
	seCriticalDamage_ = std::make_unique<Se>("CriticalDamage", engine_->LoadAudio("./Assets/Sounds/se/critical_damage.mp3"));

	// 武器ダメージのSE
	seWeaponDamage_ = std::make_unique<Se>("WeaponDamage", engine_->LoadAudio("./Assets/Sounds/se/weaponDamage.mp3"));

	// 武器破壊のSE
	seWeaponBreak_ = std::make_unique<Se>("WeaponBreak", engine_->LoadAudio("./Assets/Sounds/se/weaponBreak.mp3"));

	// ロックオンのSE
	seLockOn_ = std::make_unique<Se>("LockOn", engine_->LoadAudio("./Assets/Sounds/se/lockOn.mp3"));

	// 勝利のSE
	seWin_ = std::make_unique<Se>("Win", engine_->LoadAudio("./Assets/Sounds/se/win.mp3"));

	// 敗北のSE
	seLose_ = std::make_unique<Se>("Lose", engine_->LoadAudio("./Assets/Sounds/se/lose.mp3"));

	// チャージ開始のSE
	seChargeStart_ = std::make_unique<Se>("ChargeStart", engine_->LoadAudio("./Assets/Sounds/se/chargeStart.mp3"));

	// チャージ完了のSE
	seChargeComplete_ = std::make_unique<Se>("ChargeComplete", engine_->LoadAudio("./Assets/Sounds/se/chargeComplete.mp3"));

	// チャージ攻撃のダメージSE
	seChargeAttackDamage_ = std::make_unique<Se>("ChargeAttackDamage", engine_->LoadAudio("./Assets/Sounds/se/chargeAttackDamage.mp3"));
}