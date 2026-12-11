#pragma once
#include <json.hpp>
#include <fstream>
#include <string>
#include <vector>
#include "../LightData/LightData.h"

using json = nlohmann::json;

/// @brief ライト要素のデータをJSON形式で保存する
/// @param elements 
/// @return 
inline json ToJsonData(const std::vector<LightElementData>& elements)
{
	json j = json::array();
	for (const auto& elem : elements)
	{
		json elemJson;
		elemJson["name"] = elem.name;
		elemJson["lightType"] = static_cast<int>(elem.lightType);
		
		// ライトの種類に応じてパラメータを保存
		if (elem.light && elem.lightType == Engine::Light::Type::Directional)
		{
			auto* dirLight = dynamic_cast<LightDirectional*>(elem.light.get());
			elemJson["direction"] = { dirLight->GetParam()->direction.x, dirLight->GetParam()->direction.y, dirLight->GetParam()->direction.z};
			elemJson["intensity"] = dirLight->GetParam()->intensity;
			elemJson["color"] = { dirLight->GetParam()->color.x, dirLight->GetParam()->color.y, dirLight->GetParam()->color.z };
			elemJson["position"] = { dirLight->GetParam()->position.x, dirLight->GetParam()->position.y, dirLight->GetParam()->position.z };
			elemJson["size"] = { dirLight->GetParam()->size.x, dirLight->GetParam()->size.y };
			elemJson["minDepth"] = dirLight->GetParam()->minDepth;
			elemJson["maxDepth"] = dirLight->GetParam()->maxDepth;
		}
		else if (elem.light && elem.lightType == Engine::Light::Type::Point)
		{
			auto* pointLight = dynamic_cast<LightPoint*>(elem.light.get());
			elemJson["position"] = { pointLight->GetParam()->position.x, pointLight->GetParam()->position.y, pointLight->GetParam()->position.z };
			elemJson["intensity"] = pointLight->GetParam()->intensity;
			elemJson["color"] = { pointLight->GetParam()->color.x, pointLight->GetParam()->color.y, pointLight->GetParam()->color.z };
			elemJson["radius"] = pointLight->GetParam()->radius;
			elemJson["decay"] = pointLight->GetParam()->decay;

		}
		else if (elem.light && elem.lightType == Engine::Light::Type::Spot)
		{
			auto* spotLight = dynamic_cast<LightSpot*>(elem.light.get());
			elemJson["position"] = { spotLight->GetParam()->position.x, spotLight->GetParam()->position.y, spotLight->GetParam()->position.z };
			elemJson["direction"] = { spotLight->GetParam()->direction.x, spotLight->GetParam()->direction.y, spotLight->GetParam()->direction.z };
			elemJson["intensity"] = spotLight->GetParam()->intensity;
			elemJson["color"] = { spotLight->GetParam()->color.x, spotLight->GetParam()->color.y, spotLight->GetParam()->color.z };
			elemJson["distance"] = spotLight->GetParam()->distance;
			elemJson["decay"] = spotLight->GetParam()->decay;
			elemJson["cosAngle"] = spotLight->GetParam()->cosAngle;
			elemJson["cosFalloffStart"] = spotLight->GetParam()->cosFalloffStart;
		}

		j.push_back(elemJson);
	}
	return j;
}

/// @brief JSONからライト要素のデータを読み込む
/// @param j 
/// @return 
inline std::vector<LightElementData> FromJsonData(const json& j)
{
	std::vector<LightElementData> elements;
	for (auto& elemJson : j)
	{
		LightElementData data;
		data.name = elemJson.value("name", "Unnamed");
		data.lightType = static_cast<Engine::Light::Type>(elemJson.value("lightType", 0));

		// 種類がNoneの場合はスキップ
		if (data.lightType == Engine::Light::Type::None)continue;

		// ライトの種類に応じてパラメータを復元
		if (data.lightType == Engine::Light::Type::Directional)
		{
			data.light = std::make_unique<LightDirectional>(data.name);
			auto* dirLight = dynamic_cast<LightDirectional*>(data.light.get());
			dirLight->GetParam()->direction = { elemJson["direction"][0], elemJson["direction"][1], elemJson["direction"][2] };
			dirLight->GetParam()->intensity = elemJson.value("intensity", 1.0f);
			dirLight->GetParam()->color = { elemJson["color"][0], elemJson["color"][1], elemJson["color"][2] };
			dirLight->GetParam()->position = { elemJson["position"][0], elemJson["position"][1], elemJson["position"][2] };
			dirLight->GetParam()->size = { elemJson["size"][0], elemJson["size"][1] };
			dirLight->GetParam()->minDepth = elemJson.value("minDepth", 0.1f);
			dirLight->GetParam()->maxDepth = elemJson.value("maxDepth", 100.0f);
		}
		else if (data.lightType == Engine::Light::Type::Point)
		{
			data.light = std::make_unique<LightPoint>(data.name);
			auto* pointLight = dynamic_cast<LightPoint*>(data.light.get());
			pointLight->GetParam()->position = { elemJson["position"][0], elemJson["position"][1], elemJson["position"][2] };
			pointLight->GetParam()->intensity = elemJson.value("intensity", 1.0f);
			pointLight->GetParam()->color = { elemJson["color"][0], elemJson["color"][1], elemJson["color"][2] };
			pointLight->GetParam()->radius = elemJson.value("radius", 10.0f);
			pointLight->GetParam()->decay = elemJson.value("decay", 1.0f);
		}
		else if (data.lightType == Engine::Light::Type::Spot)
		{
			data.light = std::make_unique<LightSpot>(data.name);
			auto* spotLight = dynamic_cast<LightSpot*>(data.light.get());
			spotLight->GetParam()->position = { elemJson["position"][0], elemJson["position"][1], elemJson["position"][2] };
			spotLight->GetParam()->direction = { elemJson["direction"][0], elemJson["direction"][1], elemJson["direction"][2] };
			spotLight->GetParam()->intensity = elemJson.value("intensity", 1.0f);
			spotLight->GetParam()->color = { elemJson["color"][0], elemJson["color"][1], elemJson["color"][2] };
			spotLight->GetParam()->distance = elemJson.value("distance", 10.0f);
			spotLight->GetParam()->decay = elemJson.value("decay", 1.0f);
			spotLight->GetParam()->cosAngle = elemJson.value("cosAngle", 0.5f);
			spotLight->GetParam()->cosFalloffStart = elemJson.value("cosFalloffStart", 0.7f);
		}

		// リストに追加
		elements.push_back(std::move(data));
	}

	return elements;
}

/// @brief ライト要素のデータをJSON形式で保存する
/// @param filePath 
/// @param elements 
inline void ToJson(const std::string& filePath, const std::vector<LightElementData>& elements)
{
	std::ofstream file(filePath);
	if (file.is_open()) file << ToJsonData(elements).dump(4);
}

/// @brief JSONからライト要素のデータを読み込む
/// @param filePath 
/// @return 
inline std::vector<LightElementData> FromJson(const std::string& filePath)
{
	std::ifstream file(filePath);
	if (file.is_open())
	{
		json j;
		file >> j;
		auto elements = FromJsonData(j);
		file.close();
		return elements;
	}
	return{};
}