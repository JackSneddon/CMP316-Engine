#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>
#include "../Resources/Shaders/RendererCommon.h"

class Rendered : public Defenestrate::BehaviorBase
{
public:
	Rendered() = default;
	virtual ~Rendered() = default;
	DEFAULT_COPY_MOVE(Rendered);

public: // scene functions
	virtual void OnLoad() override
	{
		auto [t] = DFS_SCENE->Require<Transform>(entity);
		transform = t;
		instance.colour.a = 1.f;
	}

	virtual void OnRender() override
	{
		instance.transform = transform().Matrix();
	}

	virtual void OnDrawEditor() override
	{
		ImGui::PushItemWidth(150.f);
		ImGui::ColorPicker4("Colour", (float*)&instance.colour);
		ImGui::PopItemWidth();
		
		// search through all textures
		std::vector<std::string> names = DFS_RESOURCE_MAN->GetNamesString<Defenestrate::Texture>();
		auto name = texture ? std::string(DFS_RESOURCE_MAN->NameOf<Defenestrate::Texture>(texture)) : "NO TEXTURE SELECTED";
		Defenestrate::GUI::TextSearch("Texture: ", name, names.data(), names.size(), [&](const char* n) {
			texture = DFS_RESOURCE_MAN->HandleOf<Defenestrate::Texture>(n);
			instance.textureID = DFS_RESOURCE_MAN->Get<Defenestrate::Texture>(texture)->heapIndex;
			});

		ImGui::Checkbox("Transparent", &useTransparency);
	}

public:
	void SetColour(const float4& c) { instance.colour = c; }
	float4 GetColour() const { return instance.colour; }

	void SetTexture(const Defenestrate::ResourceHandle& handle) { texture = handle; instance.textureID = DFS_RESOURCE_MAN->Get<Defenestrate::Texture>(texture)->heapIndex; }
	Defenestrate::ResourceHandle GetTexture(const Defenestrate::ResourceHandle& handle) { return texture; }
	uint GetTextureID() const { return instance.textureID; }

	const InstanceData& GetData() const { return instance; }
	void SetData(const InstanceData& data) { instance = data; }

	void SetTransform(Behaviour<Transform> t) { transform = t; }

	void SetTransparent(const bool& set) { useTransparency = set; };
	bool UsesTransparency(){ return useTransparency; };
private:
	bool useTransparency = false;
	Defenestrate::ResourceHandle texture = 0;
	InstanceData instance;
	Behaviour<Transform> transform;
public: // serialiation
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		Defenestrate::SceneSerializer::Insert(&instance, sizeof(instance), data);
		Defenestrate::SceneSerializer::Insert(&useTransparency, sizeof(useTransparency), data);
		return data;
	}

	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		Defenestrate::SceneSerializer::ReadFrom(&instance, sizeof(instance), data);
		Defenestrate::SceneSerializer::ReadFrom(&useTransparency, sizeof(useTransparency), data);
		transform = {};
	}

};