#include "StageEditorUIPlacement.h" 
#include "StageEditor/StageSpawner/StageSpawner.h"
#include "StageEditor/StageEditorHistory/StageEditorHistory.h"
#include <numbers>

#include "Entity/Character/NPC/NPC.h"
#include "Entity/Character/Player/Player.h"
#include "Entity/Weapon/Weapon.h"

#include "StageObject/Floor/Floor.h"
#include "StageObject/Wall/Wall.h"
#include "StageObject/StaticEventTrigger/StaticEventTrigger.h"

#include "../StageEditorUIHelper/StageEditorUIHelper.h"

#include "Scene/GameScene/GameScene.h"

/// @brief コンストラクタ
/// @param spawner 
/// @param history 
StageEditorUIPlacement::StageEditorUIPlacement(StageSpawner* spawner, StageEditorHistory* history, GameScene* scene)
	: spawner_(spawner), history_(history), scene_(scene)
{ 
	// モーションマネージャのインスタンスを取得
	motionManager_ = MotionManager::GetInstance();
}

/// @brief UIの描画
/// @param placementList 
/// @param selectedIndex 
/// @param isDirty 
/// @param isPlaying
void StageEditorUIPlacement::DrawUI(std::vector<PlacementData>& placementList, int& selectedIndex, bool& isDirty,
	const std::vector<std::string>& behaviorTreeNames, const std::vector<std::string>& comboTreeNames, 
	const std::vector<std::string>& eventStageDataFileNames, const std::vector<std::string>& cutsceneNames)
{
	// オブジェクト配置モードのUIを描画
	ImGui::Text("--- オブジェクト配置 ---");

	static PlacementData sCurrentData;
	static bool sIsInitialized = false;
	if (!sIsInitialized)
	{
		sCurrentData.category = EditCategory::Character;
		sCurrentData.subType = 0;
		sCurrentData.position = Vector3(0.0f, 0.0f, 0.0f);
		sCurrentData.rotate_ = Vector3(0.0f, 0.0f, 0.0f);
		sCurrentData.scale = Vector3(1.0f, 1.0f, 1.0f);
		sCurrentData.instancePtr = std::monostate{};
		sCurrentData.name[0] = '\0';
		sCurrentData.templateName[0] = '\0';
		sCurrentData.eventType = 0;
		sCurrentData.isBattleAreaStart = false;
		sCurrentData.isGameClear = false;
		sCurrentData.eventStageDataFileName[0] = '\0';
		sCurrentData.eventCutsceneName[0] = '\0';
		sCurrentData.targetNavMeshGroupId = 0;
		sCurrentData.targetNavMeshState = true;

		sIsInitialized = true;
	}

	// 配置モードの選択
	static int sPlacementMode = 0;
	ImGui::RadioButton("テンプレートから配置", &sPlacementMode, 0); ImGui::SameLine();
	ImGui::RadioButton("ステージオブジェクト直配置", &sPlacementMode, 1);
	ImGui::Separator();

	if (sPlacementMode == 0)
	{
		// プレハブ (テンプレート) の選択
		if (ImGui::CollapsingHeader("プレハブ (テンプレート)", ImGuiTreeNodeFlags_DefaultOpen))
		{
			// 毎フレーム最新のプレハブ一覧を取得
			std::vector<std::string> prefabNames = StageEditorUIHelper::GetPrefabNames();

			// 選択中のプレハブ名プレビュー
			const char* previewPrefab = (selectedPrefabIdx_ >= 0 && selectedPrefabIdx_ < prefabNames.size())
				? prefabNames[selectedPrefabIdx_].c_str() : "テンプレートを選択...";

			if (ImGui::BeginCombo("プレハブ一覧", previewPrefab))
			{
				for (int i = 0; i < static_cast<int>(prefabNames.size()); ++i)
				{
					bool isSelected = (selectedPrefabIdx_ == i);
					if (ImGui::Selectable(prefabNames[i].c_str(), isSelected))
					{
						selectedPrefabIdx_ = i;

						// 選択されたプレハブを currentData に適用
						strcpy_s(sCurrentData.templateName, sizeof(sCurrentData.templateName), prefabNames[i].c_str());
						sCurrentData.instancePtr = std::monostate{};
					}

					// 選択されたアイテムにフォーカスを設定
					if (isSelected)
						ImGui::SetItemDefaultFocus();
				}

				ImGui::EndCombo();
			}
		}
	}
	else
	{
		// テンプレートなしの直配置パラメータ
		sCurrentData.templateName[0] = '\0'; // テンプレート名をクリア
		sCurrentData.category = EditCategory::Object;

		if (ImGui::CollapsingHeader("ステージオブジェクト設定", ImGuiTreeNodeFlags_DefaultOpen))
		{
			// ステージオブジェクトの小分類を選択するプルダウンメニューを描画
			StageEditorUIHelper::StageObjectSubTypePullDown(sCurrentData.subType, isDirty);

			// イベントトリガー選択時のみ個別の基本パラメータを設定
			if (sCurrentData.subType == static_cast<int>(StageObject::StageObjectTag::StaticEventTrigger))
			{
				StageEditorUIHelper::EventTypePullDown(sCurrentData, isDirty);
				ImGui::Checkbox("戦闘エリア開始", &sCurrentData.isBattleAreaStart);
				ImGui::Checkbox("ゲームクリア", &sCurrentData.isGameClear);
			}
		}
	}

	ImGui::Separator();

	// 生成ボタン
	if (ImGui::Button("オブジェクトを生成"))
	{
		// 新しいオブジェクトを生成する前に、現在の配置リストの状態を履歴に保存する
		history_->SaveHistory(placementList);
		isDirty = true;

		// 新しい配置データを初期化
		PlacementData newData = sCurrentData;
		newData.instancePtr = std::monostate{};

		// 実際のゲーム画面に生成してリストに追加
		if (spawner_->SpawnActualEntity(newData))
		{
			placementList.push_back(newData);
			selectedIndex = static_cast<int>(placementList.size()) - 1;
		}
	}

	ImGui::Separator();
}
