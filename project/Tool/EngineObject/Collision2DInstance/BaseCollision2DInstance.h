#pragma once
#include "Data/CollisionData/CollisionData.h"
#include "Handle/Handle.h"
#include <memory>

namespace Engine
{
	/// @brief 基底2D衝突判定インスタンス
	class BaseCollision2DInstance
	{
	public:

		/// @brief 仮想デストラクタ
		virtual ~BaseCollision2DInstance() = default;

		/// @brief 種類を取得する
		/// @return 
		Collision2D::Type GetType()const { return type_; }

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

	protected:

		/// @brief 種類
		Collision2D::Type type_;

	private:

		/// @brief 削除フラグ
		bool isDelete_ = false;

		/// @brief 衝突したかどうか
		bool isCollision_ = false;
	};
}