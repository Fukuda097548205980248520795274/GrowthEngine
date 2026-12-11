#pragma once
#include "Parameter/Parameter.h"
#include "../BehaviorTreeProjectManager/BehaviorTreeProjectManager.h"

/// @brief ビヘイビアツリーマネージャ
class BehaviorTreeFileManager : public Engine::Parameter
{
public:

	/// @brief コンストラクタ
    /// @param folderName 
    BehaviorTreeFileManager(const std::string& folderName) : Parameter(folderName) {}

	/// @brief ツリー構造をファイルに保存する
    /// @param fileName 
    /// @param nodes 
    /// @param links 
    void SaveTree(const std::string& fileName, const std::vector<EditorNode>& nodes, const std::vector<EditorLink>& links);

	/// @brief ファイルからツリー構造を読み込む
	/// @param fileName 
	/// @param outNodes 
	/// @param outLinks 
	void LoadTree(const std::string& fileName, std::vector<EditorNode>& outNodes, std::vector<EditorLink>& outLinks);



private:

	// @brief グループデータのリフレクションを登録する
    void RegisterGroupDataReflection(const std::string& fileName) override {}

	// @brief ファイルを保存する
    void SaveFile(const std::string& fileName) override {}
};

