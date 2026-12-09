#pragma once
#include <Defenestrate/DefenestrateBehaviours.h>
#include <Defenestrate/Defenestrate.h>

class Elevator : public Defenestrate::BehaviorBase
{
public:
	Elevator() = default;
	virtual ~Elevator() = default;
	DEFAULT_COPY_MOVE(Elevator)

public:
	void OnLoad() override
	{
		transform = DFS_SCENE->GetBehaviour<Transform>(entity);
		body = DFS_SCENE->GetBehaviour<PhysicsBody>(entity);
	}

	void OnPhysicsTick(const float& step) override
	{
		static float t = 0.f;
		t += step;
		
		if (transform().LocalTranslationConst().y > range.y)
		{
			up = false;
		}
		else if (transform().LocalTranslationConst().y < range.x)
		{
			up = true;
		}

		body().SetVelocity({ 0.f, up ? speed : -speed });
	}

	void OnDrawEditor() override
	{
		ImGui::InputFloat("Speed", &speed);
		ImGui::InputFloat2("Range", (float*)&range);
	}

private:
	Behaviour<Transform> transform;
	Behaviour<PhysicsBody> body;
	float speed = 1.f;
	float2 range = { 0.f,15.f };
	bool up = false;

public: // serialiation
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		Defenestrate::SceneSerializer::Insert(&speed, sizeof(speed), data);
		Defenestrate::SceneSerializer::Insert(&range, sizeof(range), data);
		return data;
	}

	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		Defenestrate::SceneSerializer::ReadFrom(&speed, sizeof(speed), data);
		Defenestrate::SceneSerializer::ReadFrom(&range, sizeof(range), data);

	}

};