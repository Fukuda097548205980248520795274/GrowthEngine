#include "Collision3DBaseData.h"
#include "../Collision3DStore.h"

#include "Func/CollisionFunc/CollisionFunc.h"
#include <cassert>

#include "EngineObject/Collision3DInstance/Collision3DInstanceSphere/Collision3DInstanceSphere.h"
#include "EngineObject/Collision3DInstance/Collision3DInstanceAABB/Collision3DInstanceAABB.h"
#include "EngineObject/Collision3DInstance/Collision3DInstanceOBB/Collision3DInstanceOBB.h"
#include "EngineObject/Collision3DInstance/Collision3DInstancePlane/Collision3DInstancePlane.h"
#include "EngineObject/Collision3DInstance/Collision3DInstanceLine/Collision3DInstanceLine.h"
#include "EngineObject/Collision3DInstance/Collision3DInstanceRay/Collision3DInstanceRay.h"
#include "EngineObject/Collision3DInstance/Collision3DInstanceSegment/Collision3DInstanceSegment.h"
#include "EngineObject/Collision3DInstance/Collision3DInstanceCapsule/Collision3DInstanceCapsule.h"

/// @brief 初期化
/// @param collisionStore 
void Engine::Collision3DBaseData::Initialize(Collision3DStore* collisionStore)
{
	// nullptrチェック
	assert(collisionStore);

	// 引数を受け取る
	collisionStore_ = collisionStore;
}

/// @brief 更新処理
void Engine::Collision3DBaseData::Update()
{
	instanceTable_.remove_if([](std::unique_ptr<BaseCollision3DInstance>& instance) 
		{
			// 衝突フラグをリセットする
			instance->SetCollision(false);

			// 衝突した相手のインスタンスをクリアする
			instance->GetHitOpponents().clear();

			// 削除フラグが立っているインスタンスは削除する
			if (instance->IsDelete()) 
			{ 
				return true; 
			}

			return false; 
		}
	);
}

/// @brief 衝突判定
void Engine::Collision3DBaseData::CollisionCheck()
{
	// 登録されているすべてのデータ
	for (auto& hCollision : collisionTable_)
	{
		// 衝突データ
		Collision3DBaseData* data = collisionStore_->GetCollisionData(hCollision);

		// 衝突対象のテーブル
		auto& instanceTable = data->GetInstanceTable();

		// インスタンス同士の当たり判定
		for (auto& myInstance : instanceTable_) for(auto& yourInstance : instanceTable)
		{
			// 同じインスタンス同士は処理しない
			if (myInstance == yourInstance)
				continue;

			// 球 球
			if (myInstance->GetType() == Collision3D::Type::Sphere && yourInstance->GetType() == Collision3D::Type::Sphere)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceSphere*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceSphere*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}
			
			// AABB AABB
			if (myInstance->GetType() == Collision3D::Type::AABB && yourInstance->GetType() == Collision3D::Type::AABB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceAABB*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceAABB*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// OBB OBB
			if (myInstance->GetType() == Collision3D::Type::OBB && yourInstance->GetType() == Collision3D::Type::OBB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceOBB*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceOBB*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 球 AABB
			if (myInstance->GetType() == Collision3D::Type::Sphere && yourInstance->GetType() == Collision3D::Type::AABB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceSphere*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceAABB*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// AABB 球
			if (myInstance->GetType() == Collision3D::Type::AABB && yourInstance->GetType() == Collision3D::Type::Sphere)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceSphere*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceAABB*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 球 OBB
			if (myInstance->GetType() == Collision3D::Type::Sphere && yourInstance->GetType() == Collision3D::Type::OBB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceSphere*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceOBB*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// OBB 球
			if (myInstance->GetType() == Collision3D::Type::OBB && yourInstance->GetType() == Collision3D::Type::Sphere)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceSphere*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceOBB*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// AABB OBB
			if (myInstance->GetType() == Collision3D::Type::AABB && yourInstance->GetType() == Collision3D::Type::OBB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceAABB*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceOBB*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// OBB AABB
			if (myInstance->GetType() == Collision3D::Type::OBB && yourInstance->GetType() == Collision3D::Type::AABB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceAABB*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceOBB*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// カプセル 球
			if (myInstance->GetType() == Collision3D::Type::Capsule && yourInstance->GetType() == Collision3D::Type::Sphere)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceCapsule*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceSphere*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 球 カプセル
			if (myInstance->GetType() == Collision3D::Type::Sphere && yourInstance->GetType() == Collision3D::Type::Capsule)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceCapsule*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceSphere*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// カプセル AABB
			if (myInstance->GetType() == Collision3D::Type::Capsule && yourInstance->GetType() == Collision3D::Type::AABB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceCapsule*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceAABB*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// AABB カプセル
			if (myInstance->GetType() == Collision3D::Type::AABB && yourInstance->GetType() == Collision3D::Type::Capsule)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceCapsule*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceAABB*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// カプセル OBB
			if (myInstance->GetType() == Collision3D::Type::Capsule && yourInstance->GetType() == Collision3D::Type::OBB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceCapsule*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceOBB*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// OBB カプセル
			if (myInstance->GetType() == Collision3D::Type::OBB && yourInstance->GetType() == Collision3D::Type::Capsule)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceCapsule*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceOBB*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 平面　球
			if (myInstance->GetType() == Collision3D::Type::Plane && yourInstance->GetType() == Collision3D::Type::Sphere)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstancePlane*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceSphere*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 球 平面
			if (myInstance->GetType() == Collision3D::Type::Sphere && yourInstance->GetType() == Collision3D::Type::Plane)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstancePlane*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceSphere*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 平面 直線
			if (myInstance->GetType() == Collision3D::Type::Plane && yourInstance->GetType() == Collision3D::Type::Line)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstancePlane*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceLine*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 直線 平面
			if (myInstance->GetType() == Collision3D::Type::Line && yourInstance->GetType() == Collision3D::Type::Plane)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstancePlane*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceLine*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 平面 半直線
			if (myInstance->GetType() == Collision3D::Type::Plane && yourInstance->GetType() == Collision3D::Type::Ray)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstancePlane*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceRay*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 半直線 平面
			if (myInstance->GetType() == Collision3D::Type::Ray && yourInstance->GetType() == Collision3D::Type::Plane)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstancePlane*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceRay*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 平面 線分
			if (myInstance->GetType() == Collision3D::Type::Plane && yourInstance->GetType() == Collision3D::Type::Segment)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstancePlane*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceSegment*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 線分 平面
			if (myInstance->GetType() == Collision3D::Type::Segment && yourInstance->GetType() == Collision3D::Type::Plane)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstancePlane*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceSegment*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// AABB 直線
			if (myInstance->GetType() == Collision3D::Type::AABB && yourInstance->GetType() == Collision3D::Type::Line)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceAABB*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceLine*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 直線 AABB
			if (myInstance->GetType() == Collision3D::Type::Line && yourInstance->GetType() == Collision3D::Type::AABB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceAABB*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceLine*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// AABB 半直線
			if (myInstance->GetType() == Collision3D::Type::AABB && yourInstance->GetType() == Collision3D::Type::Ray)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceAABB*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceRay*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 半直線 AABB
			if (myInstance->GetType() == Collision3D::Type::Ray && yourInstance->GetType() == Collision3D::Type::AABB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceAABB*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceRay*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// AABB 線分
			if (myInstance->GetType() == Collision3D::Type::AABB && yourInstance->GetType() == Collision3D::Type::Segment)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceAABB*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceSegment*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 線分 AABB
			if (myInstance->GetType() == Collision3D::Type::Segment && yourInstance->GetType() == Collision3D::Type::AABB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceAABB*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceSegment*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// OBB 直線
			if (myInstance->GetType() == Collision3D::Type::OBB && yourInstance->GetType() == Collision3D::Type::Line)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceOBB*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceLine*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 直線 OBB
			if (myInstance->GetType() == Collision3D::Type::Line && yourInstance->GetType() == Collision3D::Type::OBB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceOBB*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceLine*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// OBB 半直線
			if (myInstance->GetType() == Collision3D::Type::OBB && yourInstance->GetType() == Collision3D::Type::Ray)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceOBB*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceRay*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 半直線 OBB
			if (myInstance->GetType() == Collision3D::Type::Ray && yourInstance->GetType() == Collision3D::Type::OBB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceOBB*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceRay*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// OBB 線分 
			if (myInstance->GetType() == Collision3D::Type::OBB && yourInstance->GetType() == Collision3D::Type::Segment)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceOBB*>(myInstance.get())->GetParam(), *static_cast<Collision3DInstanceSegment*>(yourInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}

			// 線分 OBB
			if (myInstance->GetType() == Collision3D::Type::Segment && yourInstance->GetType() == Collision3D::Type::OBB)
			{
				if (CollisionCheckFunc(*static_cast<Collision3DInstanceOBB*>(yourInstance.get())->GetParam(), *static_cast<Collision3DInstanceSegment*>(myInstance.get())->GetParam()))
				{
					// 衝突フラグを立てる
					myInstance->SetCollision(true);

					// 衝突した相手のインスタンスを保存する
					myInstance->GetHitOpponents().push_back(yourInstance.get());
				}

				continue;
			}
		}
	}
}