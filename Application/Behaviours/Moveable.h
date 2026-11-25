#pragma once
#include <Defenestrate/DefenestrateBehaviours.h>
#include <Defenestrate/Defenestrate.h>

class Moveable : public Defenestrate::BehaviorBase
{
public:
	Moveable() = default;
	virtual ~Moveable() = default;
	DEFAULT_COPY_MOVE(Moveable)

public:
	void OnLoad() override
	{
		input = Defenestrate::Core::serviceLocator.Get<Defenestrate::Input>();
		platform = Defenestrate::Core::serviceLocator.Get<Defenestrate::Platform>();

		input->onMouseMoved.Subscribe([&](float2 mp, float2 md) {this->MoveTo(mp, md); });

		transform = scene->GetBehaviour<Transform>(entity);
		body = scene->GetBehaviour<PhysicsBody>(entity);

		for (auto& [h, b] : scene->GetBucket<Camera>())
		{
			cam = h;
			break;
		}
	}

	void OnPhysicsTick(const float& step) override
	{
		if (followMouse) return;
		float2 d;
		d.x = input->IsDown(Defenestrate::Key::A) ? -1.f : input->IsDown(Defenestrate::Key::D) ? 1.f : 0.f;
		d.y = input->IsDown(Defenestrate::Key::S) ? -1.f : input->IsDown(Defenestrate::Key::W) ? 1.f : 0.f;
		d *= speed;
		
		body().AddForce(d * step);
	}

	void OnDrawEditor() override
	{
		ImGui::Checkbox("Follow mouse?", &followMouse);
		ImGui::InputFloat("Speed", &speed);
	}

public:
	void MoveTo(float2 mousePos, float2 mousDelta)
	{
		if (!followMouse || !(input->RightClick())) return;
		auto dir = glm::normalize(float3(platform->DesktopToWorldCoords(mousePos, cam().frameData.view, cam().frameData.projection), 0.f) - transform().Translation());
		body().AddForce(mousDelta*speed* 0.2f);
	}

private:
	Behaviour<Camera> cam;
	Behaviour<Transform> transform;
	Behaviour<PhysicsBody> body;
	std::shared_ptr < Defenestrate::Input > input;
	std::shared_ptr < Defenestrate::Platform > platform;
	bool followMouse = false;
	float speed = 1.f;

public: // serialiation
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		Defenestrate::SceneSerializer::Insert(&followMouse, sizeof(followMouse), data);
		Defenestrate::SceneSerializer::Insert(&speed, sizeof(speed), data);
		return data;
	}

	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		Defenestrate::SceneSerializer::ReadFrom(&followMouse, sizeof(followMouse), data);
		Defenestrate::SceneSerializer::ReadFrom(&speed, sizeof(speed), data);

	}

};