#pragma once
#include "Data/CollisionData/CollisionData.h"
#include "Handle/Handle.h"
#include <vector>
#include <memory>

namespace Engine
{
	/// @brief 基底3D衝突インスタンス
	class BaseCollision3DInstance
	{
	public:

		/// @brief 仮想デストラクタ
		virtual ~BaseCollision3DInstance() = default;

		/// @brief 種類を取得する
		/// @return 
		Collision3D::Type GetType()const { return type_; }

		/// @brief 削除したかどうか
		/// @return 
		bool IsDelete()const { return isDelete_; }

		/// @brief 削除
		void Delete() { isDelete_ = true; }

		/// @brief 衝突の有無を設定する
		/// @param isCollision 
		void SetCollision(bool isCollision) { isCollision_ = isCollision; }

		/// @brief 衝突したかどうか
		/// @return 
		bool IsCollision()const { return isCollision_; }

		/// @brief 衝突した相手の衝突判定インスタンスを取得する
		/// @return 
		std::vector<BaseCollision3DInstance*>& GetHitOpponents() { return hitOpponents_; }

	protected:

		/// @brief 種類
		Collision3D::Type type_;

		/// @brief 衝突したかどうか
		bool isCollision_ = false;

		/// @brief 衝突した相手の衝突判定インスタンス
		std::vector<BaseCollision3DInstance*> hitOpponents_;

	private:

		/// @brief 削除フラグ
		bool isDelete_ = false;
	};
}