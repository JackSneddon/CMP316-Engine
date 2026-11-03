#pragma once
#include "Transform.h"
#include <Defenestrate/Defenestrate.h>

class Moveable : public Defenestrate::BehaviorBase
{
public:
	Moveable() = default;
	Moveable(Behaviour<Transform> t) : transform(t) {};
	virtual ~Moveable() = default;
	DEFAULT_COPY_MOVE(Moveable)

public:
	void OnLoad() override
	{
		input = Defenestrate::Core::serviceLocator.Get<Defenestrate::Input>();
		platform = Defenestrate::Core::serviceLocator.Get<Defenestrate::Platform>();

		input->onMouseMoved.Subscribe([&](float2 mp, float2 md) {this->MoveTo(mp, md); });
	}

	void OnTick(const float& dt) override
	{
		if (followMouse) return;
		float3 d;
		d.z = 0.f;
		d.x = input->IsDown(Defenestrate::Key::A) ? -1.f : input->IsDown(Defenestrate::Key::D) ? 1.f : 0.f;
		d.y = input->IsDown(Defenestrate::Key::S) ? -1.f : input->IsDown(Defenestrate::Key::W) ? 1.f : 0.f;
		d *= dt * 0.5f;
		
		transform().Translation() += d;
	}

	void OnDrawEditor() override
	{
		ImGui::Checkbox("Follow mouse?", &followMouse);
	}

public:
	void SetTransform(Behaviour<Transform> t) { transform = t; }
	void MoveTo(float2 mousePos, float2 mousDelta)
	{
		if (!followMouse) return;
		transform().Translation() = float3(platform->DesktopToWorldCoords(mousePos, frameData->view, frameData->projection), 0.f);
	}

public:
	FrameData* frameData;
private:
	Behaviour<Transform> transform;
	std::shared_ptr < Defenestrate::Input > input;
	std::shared_ptr < Defenestrate::Platform > platform;
	bool followMouse = false;
};