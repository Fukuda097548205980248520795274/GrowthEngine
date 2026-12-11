#pragma once
#include <json.hpp>
#include <fstream>
#include <string>
#include <vector>
#include "../ModelData/ModelData.h"

using json = nlohmann::json;

/// @brief モデル要素のデータをJSON形式で保存する
/// @param elements 
/// @return 
inline json ToJsonData(const std::vector<ModelElementData>& elements)
{
	json j = json::array();
	for (const auto& elem : elements)
	{
		json elemJson;
		elemJson["modelName"] = elem.modelName;
		elemJson["modelDirectory"] = elem.modelDirectory;
		elemJson["modelFileName"] = elem.modelFileName;
		elemJson["animationDirectory"] = elem.animationDirectory;
		elemJson["animationFileName"] = elem.animationFileName;
		elemJson["skeletonDirectory"] = elem.skeletonDirectory;
		elemJson["skeletonFileName"] = elem.skeletonFileName;
		elemJson["type"] = static_cast<int>(elem.type);

		if (elem.render3D && elem.type == Engine::Render3D::Type::StaticModel)
		{
			auto staticModel = static_cast<Render3DStaticModel*>(elem.render3D.get());

			// ブレンドモード
			elemJson["blendMode"] = static_cast<int>(staticModel->GetParam()->blendMode);
			elemJson["translate"] = {
				staticModel->GetParam()->modelTransform.translate.x,
				staticModel->GetParam()->modelTransform.translate.y,
				staticModel->GetParam()->modelTransform.translate.z
			};
			elemJson["scale"] = {
				staticModel->GetParam()->modelTransform.scale.x,
				staticModel->GetParam()->modelTransform.scale.y,
				staticModel->GetParam()->modelTransform.scale.z
			};
			elemJson["rotate"] = {
				staticModel->GetParam()->modelTransform.rotate.x,
				staticModel->GetParam()->modelTransform.rotate.y,
				staticModel->GetParam()->modelTransform.rotate.z
			};

			json meshJson = json::array();
			for (int i = 0; i < static_cast<int>(staticModel->GetParam()->meshTransforms.size()); ++i)
			{
				// メッシュごとのJSONオブジェクト
				json meshJsonItem;

				// テクスチャパスを取得
				std::string texturePath = GrowthEngine::GetInstance()->GetTextureFilePath(staticModel->GetParam()->meshMaterial[i].hTexture);
				if (!texturePath.empty())
				{
					meshJsonItem["texturePath"] = texturePath;
				}

				// 描画
				meshJsonItem["isDraw"] = staticModel->GetParam()->meshDraw[i].isDraw;

				// メッシュトランスフォーム
				meshJsonItem["translate"] = {
					staticModel->GetParam()->meshTransforms[i].translate.x,
					staticModel->GetParam()->meshTransforms[i].translate.y,
					staticModel->GetParam()->meshTransforms[i].translate.z
				};
				meshJsonItem["scale"] = {
					staticModel->GetParam()->meshTransforms[i].scale.x,
					staticModel->GetParam()->meshTransforms[i].scale.y,
					staticModel->GetParam()->meshTransforms[i].scale.z
				};
				meshJsonItem["rotate"] = {
					staticModel->GetParam()->meshTransforms[i].rotate.x,
					staticModel->GetParam()->meshTransforms[i].rotate.y,
					staticModel->GetParam()->meshTransforms[i].rotate.z
				};

				// マテリアル
				meshJsonItem["color"] = {
					staticModel->GetParam()->meshMaterial[i].color.x,
					staticModel->GetParam()->meshMaterial[i].color.y,
					staticModel->GetParam()->meshMaterial[i].color.z,
					staticModel->GetParam()->meshMaterial[i].color.w
				};
				meshJsonItem["uvTranslate"] = {
					staticModel->GetParam()->meshMaterial[i].uv.translate.x,
					staticModel->GetParam()->meshMaterial[i].uv.translate.y
				};
				meshJsonItem["uvScale"] = {
					staticModel->GetParam()->meshMaterial[i].uv.scale.x,
					staticModel->GetParam()->meshMaterial[i].uv.scale.y
				};
				meshJsonItem["uvRotate"] = staticModel->GetParam()->meshMaterial[i].uv.radius;
				meshJsonItem["environment"] = staticModel->GetParam()->meshMaterial[i].environment;
				meshJsonItem["shininess"] = staticModel->GetParam()->meshMaterial[i].shininess;
				meshJsonItem["enableLighting"] = staticModel->GetParam()->meshMaterial[i].enableLighting;
				meshJsonItem["enableDiffuse"] = staticModel->GetParam()->meshMaterial[i].enableDiffuse;
				meshJsonItem["enableHalfLambert"] = staticModel->GetParam()->meshMaterial[i].enableHalfLambert;
				meshJsonItem["enableSpecular"] = staticModel->GetParam()->meshMaterial[i].enableSpecular;
				meshJsonItem["enableBlinnPhong"] = staticModel->GetParam()->meshMaterial[i].enableBlinnPhong;
				meshJsonItem["drawShadowMap"] = staticModel->GetParam()->meshMaterial[i].drawShadowMap;
				meshJsonItem["enableShadow"] = staticModel->GetParam()->meshMaterial[i].enableShadow;

				// ブラー
				meshJsonItem["blurAfterImageMask"] = staticModel->GetParam()->meshBlur[i].afterImageMask;
				meshJsonItem["blurMotionBlurMask"] = staticModel->GetParam()->meshBlur[i].motionBlurMask;

				// アウトライン
				meshJsonItem["outlineEnable"] = staticModel->GetParam()->meshOutline[i].enableOutline;
				meshJsonItem["outlineColor"] = {
					staticModel->GetParam()->meshOutline[i].color.x,
					staticModel->GetParam()->meshOutline[i].color.y,
					staticModel->GetParam()->meshOutline[i].color.z,
					staticModel->GetParam()->meshOutline[i].color.w
				};

				// メッシュごとのJSONを追加
				meshJson.push_back(meshJsonItem);
			}

			// メッシュデータを要素のJSONに追加
			elemJson["meshData"] = meshJson;
		}
		else if (elem.render3D && elem.type == Engine::Render3D::Type::AnimationModel)
		{
			auto animationModel = static_cast<Render3DAnimationModel*>(elem.render3D.get());

			// ブレンドモード
			elemJson["blendMode"] = static_cast<int>(animationModel->GetParam()->blendMode);
			elemJson["translate"] = {
				animationModel->GetParam()->modelTransform.translate.x,
				animationModel->GetParam()->modelTransform.translate.y,
				animationModel->GetParam()->modelTransform.translate.z
			};
			elemJson["scale"] = {
				animationModel->GetParam()->modelTransform.scale.x,
				animationModel->GetParam()->modelTransform.scale.y,
				animationModel->GetParam()->modelTransform.scale.z
			};
			elemJson["rotate"] = {
				animationModel->GetParam()->modelTransform.rotate.x,
				animationModel->GetParam()->modelTransform.rotate.y,
				animationModel->GetParam()->modelTransform.rotate.z
			};

			json meshJson = json::array();
			for (int i = 0; i < static_cast<int>(animationModel->GetParam()->meshTransforms.size()); ++i)
			{
				// メッシュごとのJSONオブジェクト
				json meshJsonItem;

				// テクスチャパスを取得
				std::string texturePath = GrowthEngine::GetInstance()->GetTextureFilePath(animationModel->GetParam()->meshMaterial[i].hTexture);
				if (!texturePath.empty())
				{
					meshJsonItem["texturePath"] = texturePath;
				}

				// 描画
				meshJsonItem["isDraw"] = animationModel->GetParam()->meshDraw[i].isDraw;

				// メッシュトランスフォーム
				meshJsonItem["translate"] = {
					animationModel->GetParam()->meshTransforms[i].translate.x,
					animationModel->GetParam()->meshTransforms[i].translate.y,
					animationModel->GetParam()->meshTransforms[i].translate.z
				};
				meshJsonItem["scale"] = {
					animationModel->GetParam()->meshTransforms[i].scale.x,
					animationModel->GetParam()->meshTransforms[i].scale.y,
					animationModel->GetParam()->meshTransforms[i].scale.z
				};
				meshJsonItem["rotate"] = {
					animationModel->GetParam()->meshTransforms[i].rotate.x,
					animationModel->GetParam()->meshTransforms[i].rotate.y,
					animationModel->GetParam()->meshTransforms[i].rotate.z
				};

				// マテリアル
				meshJsonItem["color"] = {
					animationModel->GetParam()->meshMaterial[i].color.x,
					animationModel->GetParam()->meshMaterial[i].color.y,
					animationModel->GetParam()->meshMaterial[i].color.z,
					animationModel->GetParam()->meshMaterial[i].color.w
				};
				meshJsonItem["uvTranslate"] = {
					animationModel->GetParam()->meshMaterial[i].uv.translate.x,
					animationModel->GetParam()->meshMaterial[i].uv.translate.y
				};
				meshJsonItem["uvScale"] = {
					animationModel->GetParam()->meshMaterial[i].uv.scale.x,
					animationModel->GetParam()->meshMaterial[i].uv.scale.y
				};
				meshJsonItem["uvRotate"] = animationModel->GetParam()->meshMaterial[i].uv.radius;
				meshJsonItem["environment"] = animationModel->GetParam()->meshMaterial[i].environment;
				meshJsonItem["shininess"] = animationModel->GetParam()->meshMaterial[i].shininess;
				meshJsonItem["enableLighting"] = animationModel->GetParam()->meshMaterial[i].enableLighting;
				meshJsonItem["enableDiffuse"] = animationModel->GetParam()->meshMaterial[i].enableDiffuse;
				meshJsonItem["enableHalfLambert"] = animationModel->GetParam()->meshMaterial[i].enableHalfLambert;
				meshJsonItem["enableSpecular"] = animationModel->GetParam()->meshMaterial[i].enableSpecular;
				meshJsonItem["enableBlinnPhong"] = animationModel->GetParam()->meshMaterial[i].enableBlinnPhong;
				meshJsonItem["drawShadowMap"] = animationModel->GetParam()->meshMaterial[i].drawShadowMap;
				meshJsonItem["enableShadow"] = animationModel->GetParam()->meshMaterial[i].enableShadow;

				// ブラー
				meshJsonItem["blurAfterImageMask"] = animationModel->GetParam()->meshBlur[i].afterImageMask;
				meshJsonItem["blurMotionBlurMask"] = animationModel->GetParam()->meshBlur[i].motionBlurMask;

				// アウトライン
				meshJsonItem["outlineEnable"] = animationModel->GetParam()->meshOutline[i].enableOutline;
				meshJsonItem["outlineColor"] = {
					animationModel->GetParam()->meshOutline[i].color.x,
					animationModel->GetParam()->meshOutline[i].color.y,
					animationModel->GetParam()->meshOutline[i].color.z,
					animationModel->GetParam()->meshOutline[i].color.w
				};

				// メッシュごとのJSONを追加
				meshJson.push_back(meshJsonItem);
			}

			// メッシュデータを要素のJSONに追加
			elemJson["meshData"] = meshJson;
		}
		else if (elem.render3D && elem.type == Engine::Render3D::Type::SkinningModel)
		{
			auto skinningModel = static_cast<Render3DSkinningModel*>(elem.render3D.get());

			// ブレンドモード
			elemJson["blendMode"] = static_cast<int>(skinningModel->GetParam()->blendMode);
			elemJson["translate"] = {
				skinningModel->GetParam()->modelTransform.translate.x,
				skinningModel->GetParam()->modelTransform.translate.y,
				skinningModel->GetParam()->modelTransform.translate.z
			};
			elemJson["scale"] = {
				skinningModel->GetParam()->modelTransform.scale.x,
				skinningModel->GetParam()->modelTransform.scale.y,
				skinningModel->GetParam()->modelTransform.scale.z
			};
			elemJson["rotate"] = {
				skinningModel->GetParam()->modelTransform.rotate.x,
				skinningModel->GetParam()->modelTransform.rotate.y,
				skinningModel->GetParam()->modelTransform.rotate.z
			};

			json meshJson = json::array();
			for (int i = 0; i < static_cast<int>(skinningModel->GetParam()->meshTransforms.size()); ++i)
			{
				// メッシュごとのJSONオブジェクト
				json meshJsonItem;

				// テクスチャパスを取得
				std::string texturePath = GrowthEngine::GetInstance()->GetTextureFilePath(skinningModel->GetParam()->meshMaterial[i].hTexture);
				if (!texturePath.empty())
				{
					meshJsonItem["texturePath"] = texturePath;
				}

				// 描画
				meshJsonItem["isDraw"] = skinningModel->GetParam()->meshDraw[i].isDraw;

				// メッシュトランスフォーム
				meshJsonItem["translate"] = {
					skinningModel->GetParam()->meshTransforms[i].translate.x,
					skinningModel->GetParam()->meshTransforms[i].translate.y,
					skinningModel->GetParam()->meshTransforms[i].translate.z
				};
				meshJsonItem["scale"] = {
					skinningModel->GetParam()->meshTransforms[i].scale.x,
					skinningModel->GetParam()->meshTransforms[i].scale.y,
					skinningModel->GetParam()->meshTransforms[i].scale.z
				};
				meshJsonItem["rotate"] = {
					skinningModel->GetParam()->meshTransforms[i].rotate.x,
					skinningModel->GetParam()->meshTransforms[i].rotate.y,
					skinningModel->GetParam()->meshTransforms[i].rotate.z
				};

				// マテリアル
				meshJsonItem["color"] = {
					skinningModel->GetParam()->meshMaterial[i].color.x,
					skinningModel->GetParam()->meshMaterial[i].color.y,
					skinningModel->GetParam()->meshMaterial[i].color.z,
					skinningModel->GetParam()->meshMaterial[i].color.w
				};
				meshJsonItem["uvTranslate"] = {
					skinningModel->GetParam()->meshMaterial[i].uv.translate.x,
					skinningModel->GetParam()->meshMaterial[i].uv.translate.y
				};
				meshJsonItem["uvScale"] = {
					skinningModel->GetParam()->meshMaterial[i].uv.scale.x,
					skinningModel->GetParam()->meshMaterial[i].uv.scale.y
				};
				meshJsonItem["uvRotate"] = skinningModel->GetParam()->meshMaterial[i].uv.radius;
				meshJsonItem["environment"] = skinningModel->GetParam()->meshMaterial[i].environment;
				meshJsonItem["shininess"] = skinningModel->GetParam()->meshMaterial[i].shininess;
				meshJsonItem["enableLighting"] = skinningModel->GetParam()->meshMaterial[i].enableLighting;
				meshJsonItem["enableDiffuse"] = skinningModel->GetParam()->meshMaterial[i].enableDiffuse;
				meshJsonItem["enableHalfLambert"] = skinningModel->GetParam()->meshMaterial[i].enableHalfLambert;
				meshJsonItem["enableSpecular"] = skinningModel->GetParam()->meshMaterial[i].enableSpecular;
				meshJsonItem["enableBlinnPhong"] = skinningModel->GetParam()->meshMaterial[i].enableBlinnPhong;
				meshJsonItem["drawShadowMap"] = skinningModel->GetParam()->meshMaterial[i].drawShadowMap;
				meshJsonItem["enableShadow"] = skinningModel->GetParam()->meshMaterial[i].enableShadow;

				// ブラー
				meshJsonItem["blurAfterImageMask"] = skinningModel->GetParam()->meshBlur[i].afterImageMask;
				meshJsonItem["blurMotionBlurMask"] = skinningModel->GetParam()->meshBlur[i].motionBlurMask;

				// アウトライン
				meshJsonItem["outlineEnable"] = skinningModel->GetParam()->meshOutline[i].enableOutline;
				meshJsonItem["outlineColor"] = {
					skinningModel->GetParam()->meshOutline[i].color.x,
					skinningModel->GetParam()->meshOutline[i].color.y,
					skinningModel->GetParam()->meshOutline[i].color.z,
					skinningModel->GetParam()->meshOutline[i].color.w
				};

				// メッシュごとのJSONを追加
				meshJson.push_back(meshJsonItem);
			}

			// メッシュデータを要素のJSONに追加
			elemJson["meshData"] = meshJson;
		}
		else if (elem.render3D && elem.type == Engine::Render3D::Type::UVSphere)
		{
			auto uvSphere = static_cast<Render3DUVSphere*>(elem.render3D.get());

			// ブレンドモード
			elemJson["blendMode"] = static_cast<int>(uvSphere->GetParam()->blendMode);

			// テクスチャパスを取得
			std::string texturePath = GrowthEngine::GetInstance()->GetTextureFilePath(uvSphere->GetParam()->material.hTexture);
			if (!texturePath.empty())
			{
				elemJson["texturePath"] = texturePath;
			}

			// 描画
			elemJson["isDraw"] = uvSphere->GetParam()->draw.isDraw;

			// トランスフォーム
			elemJson["translate"] = {
				uvSphere->GetParam()->transform.translate.x,
				uvSphere->GetParam()->transform.translate.y,
				uvSphere->GetParam()->transform.translate.z
			};
			elemJson["scale"] = {
				uvSphere->GetParam()->transform.scale.x,
				uvSphere->GetParam()->transform.scale.y,
				uvSphere->GetParam()->transform.scale.z
			};
			elemJson["rotate"] = {
				uvSphere->GetParam()->transform.rotate.x,
				uvSphere->GetParam()->transform.rotate.y,
				uvSphere->GetParam()->transform.rotate.z
			};

			// マテリアル
			elemJson["color"] = {
				uvSphere->GetParam()->material.color.x,
				uvSphere->GetParam()->material.color.y,
				uvSphere->GetParam()->material.color.z,
				uvSphere->GetParam()->material.color.w
			};
			elemJson["uvTranslate"] = {
				uvSphere->GetParam()->material.uv.translate.x,
				uvSphere->GetParam()->material.uv.translate.y
			};
			elemJson["uvScale"] = {
				uvSphere->GetParam()->material.uv.scale.x,
				uvSphere->GetParam()->material.uv.scale.y
			};
			elemJson["uvRotate"] = uvSphere->GetParam()->material.uv.radius;
			elemJson["environment"] = uvSphere->GetParam()->material.environment;
			elemJson["shininess"] = uvSphere->GetParam()->material.shininess;
			elemJson["enableLighting"] = uvSphere->GetParam()->material.enableLighting;
			elemJson["enableDiffuse"] = uvSphere->GetParam()->material.enableDiffuse;
			elemJson["enableHalfLambert"] = uvSphere->GetParam()->material.enableHalfLambert;
			elemJson["enableSpecular"] = uvSphere->GetParam()->material.enableSpecular;
			elemJson["enableBlinnPhong"] = uvSphere->GetParam()->material.enableBlinnPhong;
			elemJson["drawShadowMap"] = uvSphere->GetParam()->material.drawShadowMap;
			elemJson["enableShadow"] = uvSphere->GetParam()->material.enableShadow;

			// 分割
			elemJson["rings"] = uvSphere->GetParam()->division.rings;
			elemJson["slices"] = uvSphere->GetParam()->division.slices;

			// ブラー
			elemJson["blurAfterImageMask"] = uvSphere->GetParam()->blur.afterImageMask;
			elemJson["blurMotionBlurMask"] = uvSphere->GetParam()->blur.motionBlurMask;

			// アウトライン
			elemJson["outlineEnable"] = uvSphere->GetParam()->outline.enableOutline;
			elemJson["outlineColor"] = {
				uvSphere->GetParam()->outline.color.x,
				uvSphere->GetParam()->outline.color.y,
				uvSphere->GetParam()->outline.color.z,
				uvSphere->GetParam()->outline.color.w
			};
		}
		else if (elem.render3D && elem.type == Engine::Render3D::Type::Ring)
		{
			auto ring = static_cast<Render3DRing*>(elem.render3D.get());

			// ブレンドモード
			elemJson["blendMode"] = static_cast<int>(ring->GetParam()->blendMode);

			// テクスチャパスを取得
			std::string texturePath = GrowthEngine::GetInstance()->GetTextureFilePath(ring->GetParam()->material.hTexture);
			if (!texturePath.empty())
			{
				elemJson["texturePath"] = texturePath;
			}

			// 描画
			elemJson["isDraw"] = ring->GetParam()->draw.isDraw;

			// トランスフォーム
			elemJson["translate"] = {
				ring->GetParam()->transform.translate.x,
				ring->GetParam()->transform.translate.y,
				ring->GetParam()->transform.translate.z
			};
			elemJson["scale"] = {
				ring->GetParam()->transform.scale.x,
				ring->GetParam()->transform.scale.y,
				ring->GetParam()->transform.scale.z
			};
			elemJson["rotate"] = {
				ring->GetParam()->transform.rotate.x,
				ring->GetParam()->transform.rotate.y,
				ring->GetParam()->transform.rotate.z
			};

			// マテリアル
			elemJson["color"] = {
				ring->GetParam()->material.color.x,
				ring->GetParam()->material.color.y,
				ring->GetParam()->material.color.z,
				ring->GetParam()->material.color.w
			};
			elemJson["uvTranslate"] = {
				ring->GetParam()->material.uv.translate.x,
				ring->GetParam()->material.uv.translate.y
			};
			elemJson["uvScale"] = {
				ring->GetParam()->material.uv.scale.x,
				ring->GetParam()->material.uv.scale.y
			};
			elemJson["uvRotate"] = ring->GetParam()->material.uv.radius;
			elemJson["environment"] = ring->GetParam()->material.environment;
			elemJson["shininess"] = ring->GetParam()->material.shininess;
			elemJson["enableLighting"] = ring->GetParam()->material.enableLighting;
			elemJson["enableDiffuse"] = ring->GetParam()->material.enableDiffuse;
			elemJson["enableHalfLambert"] = ring->GetParam()->material.enableHalfLambert;
			elemJson["enableSpecular"] = ring->GetParam()->material.enableSpecular;
			elemJson["enableBlinnPhong"] = ring->GetParam()->material.enableBlinnPhong;
			elemJson["drawShadowMap"] = ring->GetParam()->material.drawShadowMap;
			elemJson["enableShadow"] = ring->GetParam()->material.enableShadow;

			// 分割
			elemJson["slices"] = ring->GetParam()->division.slices;

			// サイズ
			elemJson["startAngle"] = ring->GetParam()->size.startAngle;
			elemJson["endAngle"] = ring->GetParam()->size.endAngle;
			elemJson["startInRadius"] = ring->GetParam()->size.startInRadius;
			elemJson["startOutRadius"] = ring->GetParam()->size.startOutRadius;
			elemJson["endInRadius"] = ring->GetParam()->size.endInRadius;
			elemJson["endOutRadius"] = ring->GetParam()->size.endOutRadius;

			// ブラー
			elemJson["blurAfterImageMask"] = ring->GetParam()->blur.afterImageMask;
			elemJson["blurMotionBlurMask"] = ring->GetParam()->blur.motionBlurMask;

			// アウトライン
			elemJson["outlineEnable"] = ring->GetParam()->outline.enableOutline;
			elemJson["outlineColor"] = {
				ring->GetParam()->outline.color.x,
				ring->GetParam()->outline.color.y,
				ring->GetParam()->outline.color.z,
				ring->GetParam()->outline.color.w
			};
		}
		else if (elem.render3D && elem.type == Engine::Render3D::Type::Cylinder)
		{
			auto cylinder = static_cast<Render3DCylinder*>(elem.render3D.get());

			// ブレンドモード
			elemJson["blendMode"] = static_cast<int>(cylinder->GetParam()->blendMode);

			// テクスチャパスを取得
			std::string texturePath = GrowthEngine::GetInstance()->GetTextureFilePath(cylinder->GetParam()->material.hTexture);
			if (!texturePath.empty())
			{
				elemJson["texturePath"] = texturePath;
			}

			// 描画
			elemJson["isDraw"] = cylinder->GetParam()->draw.isDraw;

			// トランスフォーム
			elemJson["translate"] = {
				cylinder->GetParam()->transform.translate.x,
				cylinder->GetParam()->transform.translate.y,
				cylinder->GetParam()->transform.translate.z
			};
			elemJson["scale"] = {
				cylinder->GetParam()->transform.scale.x,
				cylinder->GetParam()->transform.scale.y,
				cylinder->GetParam()->transform.scale.z
			};
			elemJson["rotate"] = {
				cylinder->GetParam()->transform.rotate.x,
				cylinder->GetParam()->transform.rotate.y,
				cylinder->GetParam()->transform.rotate.z
			};

			// マテリアル
			elemJson["color"] = {
				cylinder->GetParam()->material.color.x,
				cylinder->GetParam()->material.color.y,
				cylinder->GetParam()->material.color.z,
				cylinder->GetParam()->material.color.w
			};
			elemJson["uvTranslate"] = {
				cylinder->GetParam()->material.uv.translate.x,
				cylinder->GetParam()->material.uv.translate.y
			};
			elemJson["uvScale"] = {
				cylinder->GetParam()->material.uv.scale.x,
				cylinder->GetParam()->material.uv.scale.y
			};
			elemJson["uvRotate"] = cylinder->GetParam()->material.uv.radius;
			elemJson["environment"] = cylinder->GetParam()->material.environment;
			elemJson["shininess"] = cylinder->GetParam()->material.shininess;
			elemJson["enableLighting"] = cylinder->GetParam()->material.enableLighting;
			elemJson["enableDiffuse"] = cylinder->GetParam()->material.enableDiffuse;
			elemJson["enableHalfLambert"] = cylinder->GetParam()->material.enableHalfLambert;
			elemJson["enableSpecular"] = cylinder->GetParam()->material.enableSpecular;
			elemJson["enableBlinnPhong"] = cylinder->GetParam()->material.enableBlinnPhong;
			elemJson["drawShadowMap"] = cylinder->GetParam()->material.drawShadowMap;
			elemJson["enableShadow"] = cylinder->GetParam()->material.enableShadow;

			// 分割
			elemJson["slices"] = cylinder->GetParam()->division.slices;

			// サイズ
			elemJson["topRadius"] = cylinder->GetParam()->size.topRadius;
			elemJson["bottomRadius"] = cylinder->GetParam()->size.bottomRadius;
			elemJson["height"] = cylinder->GetParam()->size.height;

			// ブラー
			elemJson["blurAfterImageMask"] = cylinder->GetParam()->blur.afterImageMask;
			elemJson["blurMotionBlurMask"] = cylinder->GetParam()->blur.motionBlurMask;

			// アウトライン
			elemJson["outlineEnable"] = cylinder->GetParam()->outline.enableOutline;
			elemJson["outlineColor"] = {
				cylinder->GetParam()->outline.color.x,
				cylinder->GetParam()->outline.color.y,
				cylinder->GetParam()->outline.color.z,
				cylinder->GetParam()->outline.color.w
			};
		}

		j.push_back(elemJson);
	}
	return j;
}

/// @brief JSONデータからモデル要素のリストを復元する
/// @param 
/// @return 
inline std::vector<ModelElementData> FromJsonData(const json& j,
	const std::map<std::pair<std::string, std::string>, ModelHandle>& loadedModels,
	const std::map<std::pair<std::string, std::string>, AnimationHandle>& loadedAnimations,
	const std::map<std::pair<std::string, std::string>, SkeletonHandle>& loadedSkeletons)
{
	std::vector<ModelElementData> elements;

	for (const auto& elemJson : j)
	{
		ModelElementData elem;
		elem.modelName = elemJson.value("modelName", "");
		elem.modelDirectory = elemJson.value("modelDirectory", "");
		elem.modelFileName = elemJson.value("modelFileName", "");
		elem.animationDirectory = elemJson.value("animationDirectory", "");
		elem.animationFileName = elemJson.value("animationFileName", "");
		elem.skeletonDirectory = elemJson.value("skeletonDirectory", "");
		elem.skeletonFileName = elemJson.value("skeletonFileName", "");
		elem.type = static_cast<Engine::Render3D::Type>(elemJson.value("type", 0));

		// なしの場合はスキップ
		if (elem.type == Engine::Render3D::Type::None)continue;

		// 3D描画オブジェクトを生成
		if (elem.type == Engine::Render3D::Type::StaticModel)
		{
			ModelHandle hModel = 0;
			auto itModel = loadedModels.find({ elem.modelDirectory, elem.modelFileName });
			if (itModel != loadedModels.end()) hModel = itModel->second;

			elem.render3D = std::make_unique<Render3DStaticModel>(hModel, elem.modelName);
			auto staticModel = static_cast<Render3DStaticModel*>(elem.render3D.get());
			
			// ブレンドモードを復元
			staticModel->GetParam()->blendMode = static_cast<BlendMode>(elemJson.value("blendMode", 0));

			// トランスフォームを復元
			staticModel->GetParam()->modelTransform.translate.x = elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[0];
			staticModel->GetParam()->modelTransform.translate.y = elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[1];
			staticModel->GetParam()->modelTransform.translate.z = elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[2];

			staticModel->GetParam()->modelTransform.scale.x = elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[0];
			staticModel->GetParam()->modelTransform.scale.y = elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[1];
			staticModel->GetParam()->modelTransform.scale.z = elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[2];

			staticModel->GetParam()->modelTransform.rotate.x = elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[0];
			staticModel->GetParam()->modelTransform.rotate.y = elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[1];
			staticModel->GetParam()->modelTransform.rotate.z = elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[2];

			// メッシュデータを復元
			size_t meshCount = elemJson["meshData"].size();
			staticModel->GetParam()->meshTransforms.resize(meshCount);
			staticModel->GetParam()->meshMaterial.resize(meshCount);
			staticModel->GetParam()->meshBlur.resize(meshCount);
			staticModel->GetParam()->meshOutline.resize(meshCount);

			
			for (int i = 0; i < static_cast<int>(staticModel->GetParam()->meshTransforms.size()); ++i)
			{
				// 描画
				staticModel->GetParam()->meshDraw[i].isDraw = elemJson["meshData"][i].value("isDraw", true);

				staticModel->GetParam()->meshTransforms[i].translate.x = elemJson["meshData"][i].value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[0];
				staticModel->GetParam()->meshTransforms[i].translate.y = elemJson["meshData"][i].value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[1];
				staticModel->GetParam()->meshTransforms[i].translate.z = elemJson["meshData"][i].value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[2];

				staticModel->GetParam()->meshTransforms[i].scale.x = elemJson["meshData"][i].value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[0];
				staticModel->GetParam()->meshTransforms[i].scale.y = elemJson["meshData"][i].value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[1];
				staticModel->GetParam()->meshTransforms[i].scale.z = elemJson["meshData"][i].value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[2];

				staticModel->GetParam()->meshTransforms[i].rotate.x = elemJson["meshData"][i].value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[0];
				staticModel->GetParam()->meshTransforms[i].rotate.y = elemJson["meshData"][i].value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[1];
				staticModel->GetParam()->meshTransforms[i].rotate.z = elemJson["meshData"][i].value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[2];

				// テクスチャパスを取得
				std::string texturePath = elemJson["meshData"][i].value("texturePath", "");
				if (!texturePath.empty())
				{
					// パスからテクスチャをロード（または取得）し、新しいハンドルを発行する
					staticModel->GetParam()->meshMaterial[i].hTexture = GrowthEngine::GetInstance()->LoadTexture(texturePath);
				}
				else
				{
					staticModel->GetParam()->meshMaterial[i].hTexture = GrowthEngine::GetInstance()->LoadTexture("./Assets/Textures/white2x2.png");
				}

				// マテリアルを復元
				staticModel->GetParam()->meshMaterial[i].color.x = elemJson["meshData"][i].value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[0];
				staticModel->GetParam()->meshMaterial[i].color.y = elemJson["meshData"][i].value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[1];
				staticModel->GetParam()->meshMaterial[i].color.z = elemJson["meshData"][i].value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[2];
				staticModel->GetParam()->meshMaterial[i].color.w = elemJson["meshData"][i].value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[3];

				staticModel->GetParam()->meshMaterial[i].uv.translate.x = elemJson["meshData"][i].value("uvTranslate", std::vector<float>{0.0f, 0.0f})[0];
				staticModel->GetParam()->meshMaterial[i].uv.translate.y = elemJson["meshData"][i].value("uvTranslate", std::vector<float>{0.0f, 0.0f})[1];


				staticModel->GetParam()->meshMaterial[i].uv.scale = {
					elemJson["meshData"][i].value("uvScale", std::vector<float>{1.0f, 1.0f})[0],
					elemJson["meshData"][i].value("uvScale", std::vector<float>{1.0f, 1.0f})[1]
				};

				staticModel->GetParam()->meshMaterial[i].uv.radius = elemJson["meshData"][i].value("uvRotate", 0.0f);
				staticModel->GetParam()->meshMaterial[i].environment = elemJson["meshData"][i].value("environment", 0.0f);
				staticModel->GetParam()->meshMaterial[i].shininess = elemJson["meshData"][i].value("shininess", 0.0f);
				staticModel->GetParam()->meshMaterial[i].enableLighting = elemJson["meshData"][i].value("enableLighting", false);
				staticModel->GetParam()->meshMaterial[i].enableDiffuse = elemJson["meshData"][i].value("enableDiffuse", false);
				staticModel->GetParam()->meshMaterial[i].enableHalfLambert = elemJson["meshData"][i].value("enableHalfLambert", false);
				staticModel->GetParam()->meshMaterial[i].enableSpecular = elemJson["meshData"][i].value("enableSpecular", false);
				staticModel->GetParam()->meshMaterial[i].enableBlinnPhong = elemJson["meshData"][i].value("enableBlinnPhong", false);
				staticModel->GetParam()->meshMaterial[i].drawShadowMap = elemJson["meshData"][i].value("drawShadowMap", false);
				staticModel->GetParam()->meshMaterial[i].enableShadow = elemJson["meshData"][i].value("enableShadow", false);

				// ブラーを復元
				staticModel->GetParam()->meshBlur[i].afterImageMask = elemJson["meshData"][i].value("blurAfterImageMask", 0.0f);
				staticModel->GetParam()->meshBlur[i].motionBlurMask = elemJson["meshData"][i].value("blurMotionBlurMask", 0.0f);

				// アウトラインを復元
				staticModel->GetParam()->meshOutline[i].enableOutline = elemJson["meshData"][i].value("outlineEnable", false);
				staticModel->GetParam()->meshOutline[i].color = {
					elemJson["meshData"][i].value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[0],
					elemJson["meshData"][i].value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[1],
					elemJson["meshData"][i].value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[2],
					elemJson["meshData"][i].value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[3]
				};
			}
		}
		else if (elem.type == Engine::Render3D::Type::AnimationModel)
		{
			// モデルハンドルを取得
			ModelHandle hModel = 0;
			auto itModel = loadedModels.find({ elem.modelDirectory, elem.modelFileName });
			if (itModel != loadedModels.end()) hModel = itModel->second;

			// アニメーションハンドルを取得
			AnimationHandle hAnimation = 0;
			auto itAnimation = loadedAnimations.find({ elem.animationDirectory, elem.animationFileName });
			if (itAnimation != loadedAnimations.end()) hAnimation = itAnimation->second;

			elem.render3D = std::make_unique<Render3DAnimationModel>(hModel, hAnimation, elem.modelName);
			auto animationModel = static_cast<Render3DAnimationModel*>(elem.render3D.get());

			// ブレンドモードを復元
			animationModel->GetParam()->blendMode = static_cast<BlendMode>(elemJson.value("blendMode", 0));

			// トランスフォームを復元
			animationModel->GetParam()->modelTransform.translate = {
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
			};
			animationModel->GetParam()->modelTransform.scale = {
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[0],
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[1],
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[2]
			};
			animationModel->GetParam()->modelTransform.rotate = {
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
			};

			// メッシュデータを復元
			size_t meshCount = elemJson["meshData"].size();
			animationModel->GetParam()->meshTransforms.resize(meshCount);
			animationModel->GetParam()->meshMaterial.resize(meshCount);
			animationModel->GetParam()->meshBlur.resize(meshCount);
			animationModel->GetParam()->meshOutline.resize(meshCount);

			for (int i = 0; i < static_cast<int>(animationModel->GetParam()->meshTransforms.size()); ++i)
			{
				// 描画
				animationModel->GetParam()->meshDraw[i].isDraw = elemJson["meshData"][i].value("isDraw", true);

				// メッシュトランスフォームを復元
				animationModel->GetParam()->meshTransforms[i].translate = {
					elemJson["meshData"][i].value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
					elemJson["meshData"][i].value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
					elemJson["meshData"][i].value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
				};
				animationModel->GetParam()->meshTransforms[i].scale = {
					elemJson["meshData"][i].value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[0],
					elemJson["meshData"][i].value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[1],
					elemJson["meshData"][i].value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[2]
				};
				animationModel->GetParam()->meshTransforms[i].rotate = {
					elemJson["meshData"][i].value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
					elemJson["meshData"][i].value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
					elemJson["meshData"][i].value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
				};

				// テクスチャパスを取得
				std::string texturePath = elemJson["meshData"][i].value("texturePath", "");
				if (!texturePath.empty())
				{
					// パスからテクスチャをロード（または取得）し、新しいハンドルを発行する
					animationModel->GetParam()->meshMaterial[i].hTexture = GrowthEngine::GetInstance()->LoadTexture(texturePath);
				}
				else
				{
					animationModel->GetParam()->meshMaterial[i].hTexture = GrowthEngine::GetInstance()->LoadTexture("./Assets/Textures/white2x2.png");
				}

				// マテリアルを復元
				animationModel->GetParam()->meshMaterial[i].color = {
					elemJson["meshData"][i].value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[0],
					elemJson["meshData"][i].value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[1],
					elemJson["meshData"][i].value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[2],
					elemJson["meshData"][i].value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[3]
				};
				animationModel->GetParam()->meshMaterial[i].uv.translate = {
					elemJson["meshData"][i].value("uvTranslate", std::vector<float>{0.0f, 0.0f})[0],
					elemJson["meshData"][i].value("uvTranslate", std::vector<float>{0.0f, 0.0f})[1]
				};
				animationModel->GetParam()->meshMaterial[i].uv.scale = {
					elemJson["meshData"][i].value("uvScale", std::vector<float>{1.0f, 1.0f})[0],
					elemJson["meshData"][i].value("uvScale", std::vector<float>{1.0f, 1.0f})[1]
				};
				animationModel->GetParam()->meshMaterial[i].uv.radius = elemJson["meshData"][i].value("uvRotate", 0.0f);
				animationModel->GetParam()->meshMaterial[i].environment = elemJson["meshData"][i].value("environment", 0.0f);
				animationModel->GetParam()->meshMaterial[i].shininess = elemJson["meshData"][i].value("shininess", 0.0f);
				animationModel->GetParam()->meshMaterial[i].enableLighting = elemJson["meshData"][i].value("enableLighting", false);
				animationModel->GetParam()->meshMaterial[i].enableDiffuse = elemJson["meshData"][i].value("enableDiffuse", false);
				animationModel->GetParam()->meshMaterial[i].enableHalfLambert = elemJson["meshData"][i].value("enableHalfLambert", false);
				animationModel->GetParam()->meshMaterial[i].enableSpecular = elemJson["meshData"][i].value("enableSpecular", false);
				animationModel->GetParam()->meshMaterial[i].enableBlinnPhong = elemJson["meshData"][i].value("enableBlinnPhong", false);
				animationModel->GetParam()->meshMaterial[i].drawShadowMap = elemJson["meshData"][i].value("drawShadowMap", false);
				animationModel->GetParam()->meshMaterial[i].enableShadow = elemJson["meshData"][i].value("enableShadow", false);

				// ブラーを復元
				animationModel->GetParam()->meshBlur[i].afterImageMask = elemJson["meshData"][i].value("blurAfterImageMask", 0.0f);
				animationModel->GetParam()->meshBlur[i].motionBlurMask = elemJson["meshData"][i].value("blurMotionBlurMask", 0.0f);

				// アウトラインを復元
				animationModel->GetParam()->meshOutline[i].enableOutline = elemJson["meshData"][i].value("outlineEnable", false);
				animationModel->GetParam()->meshOutline[i].color = {
					elemJson["meshData"][i].value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[0],
					elemJson["meshData"][i].value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[1],
					elemJson["meshData"][i].value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[2],
					elemJson["meshData"][i].value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[3]
				};
			}
		}
		else if (elem.type == Engine::Render3D::Type::SkinningModel)
		{
			// モデルハンドルを取得
			ModelHandle hModel = 0;
			auto itModel = loadedModels.find({ elem.modelDirectory, elem.modelFileName });
			if (itModel != loadedModels.end()) hModel = itModel->second;

			// アニメーションハンドルを取得
			AnimationHandle hAnimation = 0;
			auto itAnimation = loadedAnimations.find({ elem.animationDirectory, elem.animationFileName });
			if (itAnimation != loadedAnimations.end()) hAnimation = itAnimation->second;

			// スケルトンハンドルを取得
			SkeletonHandle hSkeleton = 0;
			auto itSkeleton = loadedSkeletons.find({ elem.skeletonDirectory, elem.skeletonFileName });
			if (itSkeleton != loadedSkeletons.end()) hSkeleton = itSkeleton->second;

			elem.render3D = std::make_unique<Render3DSkinningModel>(hModel, hAnimation, hSkeleton, elem.modelName);
			auto skinningModel = static_cast<Render3DSkinningModel*>(elem.render3D.get());

			// ブレンドモードを復元
			skinningModel->GetParam()->blendMode = static_cast<BlendMode>(elemJson.value("blendMode", 0));

			// トランスフォームを復元
			skinningModel->GetParam()->modelTransform.translate = {
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
			};
			skinningModel->GetParam()->modelTransform.scale = {
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[0],
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[1],
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[2]
			};
			skinningModel->GetParam()->modelTransform.rotate = {
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
			};

			// メッシュデータを復元
			size_t meshCount = elemJson["meshData"].size();
			skinningModel->GetParam()->meshTransforms.resize(meshCount);
			skinningModel->GetParam()->meshMaterial.resize(meshCount);
			skinningModel->GetParam()->meshBlur.resize(meshCount);
			skinningModel->GetParam()->meshOutline.resize(meshCount);

			for (int i = 0; i < static_cast<int>(skinningModel->GetParam()->meshTransforms.size()); ++i)
			{
				// 描画
				skinningModel->GetParam()->meshDraw[i].isDraw = elemJson["meshData"][i].value("isDraw", true);

				// メッシュトランスフォームを復元
				skinningModel->GetParam()->meshTransforms[i].translate = {
					elemJson["meshData"][i].value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
					elemJson["meshData"][i].value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
					elemJson["meshData"][i].value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
				};
				skinningModel->GetParam()->meshTransforms[i].scale = {
					elemJson["meshData"][i].value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[0],
					elemJson["meshData"][i].value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[1],
					elemJson["meshData"][i].value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[2]
				};
				skinningModel->GetParam()->meshTransforms[i].rotate = {
					elemJson["meshData"][i].value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
					elemJson["meshData"][i].value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
					elemJson["meshData"][i].value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
				};

				// テクスチャパスを取得
				std::string texturePath = elemJson["meshData"][i].value("texturePath", "");
				if (!texturePath.empty())
				{
					// パスからテクスチャをロード（または取得）し、新しいハンドルを発行する
					skinningModel->GetParam()->meshMaterial[i].hTexture = GrowthEngine::GetInstance()->LoadTexture(texturePath);
				}
				else
				{
					skinningModel->GetParam()->meshMaterial[i].hTexture = GrowthEngine::GetInstance()->LoadTexture("./Assets/Textures/white2x2.png");
				}

				// マテリアルを復元
				skinningModel->GetParam()->meshMaterial[i].color = {
					elemJson["meshData"][i].value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[0],
					elemJson["meshData"][i].value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[1],
					elemJson["meshData"][i].value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[2],
					elemJson["meshData"][i].value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[3]
				};
				skinningModel->GetParam()->meshMaterial[i].uv.translate = {
					elemJson["meshData"][i].value("uvTranslate", std::vector<float>{0.0f, 0.0f})[0],
					elemJson["meshData"][i].value("uvTranslate", std::vector<float>{0.0f, 0.0f})[1]
				};
				skinningModel->GetParam()->meshMaterial[i].uv.scale = {
					elemJson["meshData"][i].value("uvScale", std::vector<float>{1.0f, 1.0f})[0],
					elemJson["meshData"][i].value("uvScale", std::vector<float>{1.0f, 1.0f})[1]
				};
				skinningModel->GetParam()->meshMaterial[i].uv.radius = elemJson["meshData"][i].value("uvRotate", 0.0f);
				skinningModel->GetParam()->meshMaterial[i].environment = elemJson["meshData"][i].value("environment", 0.0f);
				skinningModel->GetParam()->meshMaterial[i].shininess = elemJson["meshData"][i].value("shininess", 0.0f);
				skinningModel->GetParam()->meshMaterial[i].enableLighting = elemJson["meshData"][i].value("enableLighting", false);
				skinningModel->GetParam()->meshMaterial[i].enableDiffuse = elemJson["meshData"][i].value("enableDiffuse", false);
				skinningModel->GetParam()->meshMaterial[i].enableHalfLambert = elemJson["meshData"][i].value("enableHalfLambert", false);
				skinningModel->GetParam()->meshMaterial[i].enableSpecular = elemJson["meshData"][i].value("enableSpecular", false);
				skinningModel->GetParam()->meshMaterial[i].enableBlinnPhong = elemJson["meshData"][i].value("enableBlinnPhong", false);
				skinningModel->GetParam()->meshMaterial[i].drawShadowMap = elemJson["meshData"][i].value("drawShadowMap", false);
				skinningModel->GetParam()->meshMaterial[i].enableShadow = elemJson["meshData"][i].value("enableShadow", false);

				// ブラーを復元
				skinningModel->GetParam()->meshBlur[i].afterImageMask = elemJson["meshData"][i].value("blurAfterImageMask", 0.0f);
				skinningModel->GetParam()->meshBlur[i].motionBlurMask = elemJson["meshData"][i].value("blurMotionBlurMask", 0.0f);

				// アウトラインを復元
				skinningModel->GetParam()->meshOutline[i].enableOutline = elemJson["meshData"][i].value("outlineEnable", false);
				skinningModel->GetParam()->meshOutline[i].color = {
					elemJson["meshData"][i].value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[0],
					elemJson["meshData"][i].value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[1],
					elemJson["meshData"][i].value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[2],
					elemJson["meshData"][i].value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[3]
				};
			}
		}
		else if (elem.type == Engine::Render3D::Type::UVSphere)
		{
			elem.render3D = std::make_unique<Render3DUVSphere>(elem.modelName);
			auto uvSphere = static_cast<Render3DUVSphere*>(elem.render3D.get());

			// ブレンドモードを復元
			uvSphere->GetParam()->blendMode = static_cast<BlendMode>(elemJson.value("blendMode", 0));

			// 描画
			uvSphere->GetParam()->draw.isDraw = elemJson.value("isDraw", true);

			// トランスフォームを復元
			uvSphere->GetParam()->transform.translate = {
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
			};
			uvSphere->GetParam()->transform.scale = {
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[0],
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[1],
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[2]
			};
			uvSphere->GetParam()->transform.rotate = {
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
			};

			// テクスチャパスを取得
			std::string texturePath = elemJson.value("texturePath", "");
			if (!texturePath.empty())
			{
				// パスからテクスチャをロード（または取得）し、新しいハンドルを発行する
				uvSphere->GetParam()->material.hTexture = GrowthEngine::GetInstance()->LoadTexture(texturePath);
			}
			else
			{
				uvSphere->GetParam()->material.hTexture = GrowthEngine::GetInstance()->LoadTexture("./Assets/Textures/white2x2.png");
			}

			// マテリアルを復元
			uvSphere->GetParam()->material.color = {
				elemJson.value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[0],
				elemJson.value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[1],
				elemJson.value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[2],
				elemJson.value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[3]
			};
			uvSphere->GetParam()->material.uv.translate = {
				elemJson.value("uvTranslate", std::vector<float>{0.0f, 0.0f})[0],
				elemJson.value("uvTranslate", std::vector<float>{0.0f, 0.0f})[1]
			};
			uvSphere->GetParam()->material.uv.scale = {
				elemJson.value("uvScale", std::vector<float>{1.0f, 1.0f})[0],
				elemJson.value("uvScale", std::vector<float>{1.0f, 1.0f})[1]
			};
			uvSphere->GetParam()->material.uv.radius = elemJson.value("uvRotate", 0.0f);
			uvSphere->GetParam()->material.environment = elemJson.value("environment", 0.0f);
			uvSphere->GetParam()->material.shininess = elemJson.value("shininess", 0.0f);
			uvSphere->GetParam()->material.enableLighting = elemJson.value("enableLighting", false);
			uvSphere->GetParam()->material.enableDiffuse = elemJson.value("enableDiffuse", false);
			uvSphere->GetParam()->material.enableHalfLambert = elemJson.value("enableHalfLambert", false);
			uvSphere->GetParam()->material.enableSpecular = elemJson.value("enableSpecular", false);
			uvSphere->GetParam()->material.enableBlinnPhong = elemJson.value("enableBlinnPhong", false);
			uvSphere->GetParam()->material.drawShadowMap = elemJson.value("drawShadowMap", false);
			uvSphere->GetParam()->material.enableShadow = elemJson.value("enableShadow", false);

			// 分割を復元
			uvSphere->GetParam()->division.rings = elemJson.value("rings", 0);
			uvSphere->GetParam()->division.slices = elemJson.value("slices", 0);

			// ブラーを復元
			uvSphere->GetParam()->blur.afterImageMask = elemJson.value("blurAfterImageMask", 0.0f);
			uvSphere->GetParam()->blur.motionBlurMask = elemJson.value("blurMotionBlurMask", 0.0f);

			// アウトラインを復元
			uvSphere->GetParam()->outline.enableOutline = elemJson.value("outlineEnable", false);
			uvSphere->GetParam()->outline.color = {
				elemJson.value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[0],
				elemJson.value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[1],
				elemJson.value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[2],
				elemJson.value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[3]
			};
		}
		else if (elem.type == Engine::Render3D::Type::Ring)
		{
			elem.render3D = std::make_unique<Render3DRing>(elem.modelName);
			auto ring = static_cast<Render3DRing*>(elem.render3D.get());

			// ブレンドモードを復元
			ring->GetParam()->blendMode = static_cast<BlendMode>(elemJson.value("blendMode", 0));

			// 描画
			ring->GetParam()->draw.isDraw = elemJson.value("isDraw", true);

			// トランスフォームを復元
			ring->GetParam()->transform.translate = {
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
			};
			ring->GetParam()->transform.scale = {
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[0],
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[1],
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[2]
			};
			ring->GetParam()->transform.rotate = {
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
			};

			// テクスチャパスを取得
			std::string texturePath = elemJson.value("texturePath", "");
			if (!texturePath.empty())
			{
				// パスからテクスチャをロード（または取得）し、新しいハンドルを発行する
				ring->GetParam()->material.hTexture = GrowthEngine::GetInstance()->LoadTexture(texturePath);
			}
			else
			{
				ring->GetParam()->material.hTexture = GrowthEngine::GetInstance()->LoadTexture("./Assets/Textures/white2x2.png");
			}

			// マテリアルを復元
			ring->GetParam()->material.color = {
				elemJson.value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[0],
				elemJson.value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[1],
				elemJson.value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[2],
				elemJson.value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[3]
			};
			ring->GetParam()->material.uv.translate = {
				elemJson.value("uvTranslate", std::vector<float>{0.0f, 0.0f})[0],
				elemJson.value("uvTranslate", std::vector<float>{0.0f, 0.0f})[1]
			};
			ring->GetParam()->material.uv.scale = {
				elemJson.value("uvScale", std::vector<float>{1.0f, 1.0f})[0],
				elemJson.value("uvScale", std::vector<float>{1.0f, 1.0f})[1]
			};
			ring->GetParam()->material.uv.radius = elemJson.value("uvRotate", 0.0f);
			ring->GetParam()->material.environment = elemJson.value("environment", 0.0f);
			ring->GetParam()->material.shininess = elemJson.value("shininess", 0.0f);
			ring->GetParam()->material.enableLighting = elemJson.value("enableLighting", false);
			ring->GetParam()->material.enableDiffuse = elemJson.value("enableDiffuse", false);
			ring->GetParam()->material.enableHalfLambert = elemJson.value("enableHalfLambert", false);
			ring->GetParam()->material.enableSpecular = elemJson.value("enableSpecular", false);
			ring->GetParam()->material.enableBlinnPhong = elemJson.value("enableBlinnPhong", false);
			ring->GetParam()->material.drawShadowMap = elemJson.value("drawShadowMap", false);
			ring->GetParam()->material.enableShadow = elemJson.value("enableShadow", false);

			// 分割を復元
			ring->GetParam()->division.slices = elemJson.value("slices", 0);

			// サイズを復元
			ring->GetParam()->size.startAngle = elemJson.value("startAngle", 0.0f);
			ring->GetParam()->size.endAngle = elemJson.value("endAngle", 0.0f);
			ring->GetParam()->size.startInRadius = elemJson.value("startInRadius", 0.0f);
			ring->GetParam()->size.startOutRadius = elemJson.value("startOutRadius", 0.0f);
			ring->GetParam()->size.endInRadius = elemJson.value("endInRadius", 0.0f);
			ring->GetParam()->size.endOutRadius = elemJson.value("endOutRadius", 0.0f);

			// ブラーを復元
			ring->GetParam()->blur.afterImageMask = elemJson.value("blurAfterImageMask", 0.0f);
			ring->GetParam()->blur.motionBlurMask = elemJson.value("blurMotionBlurMask", 0.0f);

			// アウトラインを復元
			ring->GetParam()->outline.enableOutline = elemJson.value("outlineEnable", false);
			ring->GetParam()->outline.color = {
				elemJson.value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[0],
				elemJson.value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[1],
				elemJson.value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[2],
				elemJson.value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 1.0f})[3]
			};
		}
		else if (elem.type == Engine::Render3D::Type::Cylinder)
		{
			elem.render3D = std::make_unique<Render3DCylinder>(elem.modelName);
			auto cylinder = static_cast<Render3DCylinder*>(elem.render3D.get());

			// ブレンドモードを復元
			cylinder->GetParam()->blendMode = static_cast<BlendMode>(elemJson.value("blendMode", 0));

			// 描画
			cylinder->GetParam()->draw.isDraw = elemJson.value("isDraw", true);

			// トランスフォームを復元
			cylinder->GetParam()->transform.translate = {
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
				elemJson.value("translate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
			};
			cylinder->GetParam()->transform.scale = {
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[0],
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[1],
				elemJson.value("scale", std::vector<float>{1.0f, 1.0f, 1.0f})[2]
			};
			cylinder->GetParam()->transform.rotate = {
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[0],
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[1],
				elemJson.value("rotate", std::vector<float>{0.0f, 0.0f, 0.0f})[2]
			};

			// テクスチャパスを取得
			std::string texturePath = elemJson.value("texturePath", "");
			if (!texturePath.empty())
			{
				// パスからテクスチャをロード（または取得）し、新しいハンドルを発行する
				cylinder->GetParam()->material.hTexture = GrowthEngine::GetInstance()->LoadTexture(texturePath);
			}
			else
			{
				cylinder->GetParam()->material.hTexture = GrowthEngine::GetInstance()->LoadTexture("./Assets/Textures/white2x2.png");
			}

			// マテリアルを復元
			cylinder->GetParam()->material.color = {
				elemJson.value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[0],
				elemJson.value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[1],
				elemJson.value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[2],
				elemJson.value("color", std::vector<float>{1.0f, 1.0f, 1.0f, 1.0f})[3]
			};
			cylinder->GetParam()->material.uv.translate = {
				elemJson.value("uvTranslate", std::vector<float>{0.0f, 0.0f})[0],
				elemJson.value("uvTranslate", std::vector<float>{0.0f, 0.0f})[1]
			};
			cylinder->GetParam()->material.uv.scale = {
				elemJson.value("uvScale", std::vector<float>{1.0f, 1.0f})[0],
				elemJson.value("uvScale", std::vector<float>{1.0f, 1.0f})[1]
			};
			cylinder->GetParam()->material.uv.radius = elemJson.value("uvRotate", 0.0f);
			cylinder->GetParam()->material.environment = elemJson.value("environment", 0.0f);
			cylinder->GetParam()->material.shininess = elemJson.value("shininess", 0.0f);
			cylinder->GetParam()->material.enableLighting = elemJson.value("enableLighting", false);
			cylinder->GetParam()->material.enableDiffuse = elemJson.value("enableDiffuse", false);
			cylinder->GetParam()->material.enableHalfLambert = elemJson.value("enableHalfLambert", false);
			cylinder->GetParam()->material.enableSpecular = elemJson.value("enableSpecular", false);
			cylinder->GetParam()->material.enableBlinnPhong = elemJson.value("enableBlinnPhong", false);
			cylinder->GetParam()->material.drawShadowMap = elemJson.value("drawShadowMap", false);
			cylinder->GetParam()->material.enableShadow = elemJson.value("enableShadow", false);

			// 分割を復元
			cylinder->GetParam()->division.slices = elemJson.value("slices", 0);

			// サイズを復元
			cylinder->GetParam()->size.topRadius = elemJson.value("topRadius", 0.0f);
			cylinder->GetParam()->size.bottomRadius = elemJson.value("bottomRadius", 0.0f);
			cylinder->GetParam()->size.height = elemJson.value("height", 0.0f);

			// ブラーを復元
			cylinder->GetParam()->blur.afterImageMask = elemJson.value("blurAfterImageMask", 0.0f);
			cylinder->GetParam()->blur.motionBlurMask = elemJson.value("blurMotionBlurMask", 0.0f);

			// アウトラインを復元
			cylinder->GetParam()->outline.enableOutline = elemJson.value("outlineEnable", false);
			cylinder->GetParam()->outline.color = {
				elemJson.value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 0.0f})[0],
				elemJson.value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 0.0f})[1],
				elemJson.value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 0.0f})[2],
				elemJson.value("outlineColor", std::vector<float>{0.0f, 0.0f, 0.0f, 0.0f})[3]
			};
		}

		elements.push_back(std::move(elem));
	}
	return elements;
}

/// @brief モデル要素のデータをJSON形式で保存する
/// @param filePath 
/// @param elements 
inline void ToJson(const std::string& filePath, const std::vector<ModelElementData>& elements)
{
	std::ofstream file(filePath);
	if (file.is_open()) file << ToJsonData(elements).dump(4);
}

/// @brief JSONからモデル要素のデータを読み込む
/// @param filePath 
/// @param loadedTextures 
/// @return 
inline std::vector<ModelElementData> FromJson(const std::string& filePath,
	const std::map<std::pair<std::string, std::string>, ModelHandle>& loadedModels,
	const std::map<std::pair<std::string, std::string>, AnimationHandle>& loadedAnimations,
	const std::map<std::pair<std::string, std::string>, SkeletonHandle>& loadedSkeletons)
{
	std::ifstream file(filePath);
	if (file.is_open())
	{
		json j;
		file >> j;
		auto elements = FromJsonData(j, loadedModels, loadedAnimations, loadedSkeletons);

		file.close();

		return elements;
	}
	return {};
}