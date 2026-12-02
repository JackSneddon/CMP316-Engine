#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>

class Rendered : public Defenestrate::BehaviorBase
{
public:
	Rendered() = default;
	virtual ~Rendered() = default;
	DEFAULT_COPY_MOVE(Rendered);

public: // scene functions
	virtual void OnLoad() override
	{
		transform = scene->GetBehaviour<Transform>(entity);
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
		int t = instance.textureID;
		ImGui::InputInt("Texture ID", &t); instance.textureID = t;
		ImGui::Checkbox("Transparent", &useTransparency);
	}

public:
	void SetColour(const float4& c) { instance.colour = c; }
	float4 GetColour() const { return instance.colour; }

	void SetTexture(const uint& i) { instance.textureID = i; }
	uint GetTextureID() const { return instance.textureID; }

	const InstanceData& GetData() const { return instance; }
	void SetData(const InstanceData& data) { instance = data; }

	void SetTransform(Behaviour<Transform> t) { transform = t; }

	void SetTransparent(const bool& set) { useTransparency = set; };
	bool UsesTransparency(){ return useTransparency; };
private:
	bool useTransparency = false;
	InstanceData instance;
	Behaviour<Transform> transform;
public: // serialiation
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		Defenestrate::SceneSerializer::Insert(&instance, sizeof(instance), data);
		return data;
	}

	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		Defenestrate::SceneSerializer::ReadFrom(&instance, sizeof(instance), data);
		transform = {};
	}

};