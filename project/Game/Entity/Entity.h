#pragma once
#include "GrowthEngine.h"

/// @brief 配置データ
struct PlacementData;

/// @brief ステージエディタの記録
class StageEditorHistory;


/// @brief エンティティ
class Entity
{
public:

	/// @brief エンティティタグ
	enum class EntityTag
	{
		None,
		Character,
		Item,
	};


public:

	
	/// @brief コンストラクタ 位置を指定して生成する
	/// @param position 
	Entity();

	/// @brief コンストラクタ
	virtual ~Entity() = default;

	/// @brief 更新処理
	virtual void Update();
	
	/// @brief 終了したかどうか
	/// @return 
	bool IsFinished()const { return isFinished_; }

	/// @brief エンティティのタグを取得する
	/// @return 
	EntityTag GetEntityTag()const { return entityTag_; }

	/// @brief 位置を取得する
	/// @return 
	Vector3 GetPosition()const { return worldTransform_->GetTranslate(); }

	/// @brief 位置を設定する
	/// @param position 
	void SetPosition(const Vector3& position) { worldTransform_->SetTranslate(position); }

	/// @brief ワールド座標を取得する
	/// @return 
	Vector3 GetWorldPosition()const { return worldTransform_->GetWorldPosition(); }

	/// @brief 回転を取得する
	/// @return 
	Quaternion GetRotation()const { return worldTransform_->GetQuaternion(); }

	/// @brief 回転を設定する
	/// @param rotation 
	void SetRotation(const Quaternion& rotation) { worldTransform_->SetRotate(rotation); }

	/// @brief 回転を設定する
	/// @param rotation 
	void SetRotation(const Vector3& rotation) { worldTransform_->SetRotate(rotation); }

	/// @brief 拡縮を設定する
	/// @param scale 
	void SetScale(const Vector3& scale) { worldTransform_->SetScale(scale); }

	/// @brief ワールドトランスフォームを取得する
	/// @return 
	WorldTransform3D* GetWorldTransform()const { return worldTransform_.get(); }

	/// @brief 削除する
	void Delete() { isFinished_ = true; }

	/// @brief エディタでの名前を設定する
	/// @param name 
	void SetEditorName(const std::string& name) { editorName_ = name; }

	/// @brief エディタでの名前を取得する
	/// @return 
	std::string GetEditorName()const { return editorName_; }

	/// @brief ビューポート内に存在するかどうかを取得する
	/// @return 
	bool IsInViewport() const;


protected:

	/// @brief 終了したかどうか
	bool isFinished_ = false;

	/// @brief エンティティのタグ
	EntityTag entityTag_;

	/// @brief ワールドトランスフォーム
	std::unique_ptr<WorldTransform3D> worldTransform_ = nullptr;

	/// @brief エディタでの名前
	std::string editorName_{};


public:

	/// @brief 更新処理が有効かどうかを設定する
	/// @param enabled 
	static void SetUpdateEnabled(bool enabled) { sUpdateEnabled_ = enabled; }


protected:

	// 更新処理が有効かどうか
	static bool sUpdateEnabled_;
};

