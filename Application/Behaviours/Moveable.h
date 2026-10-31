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
	}

	void OnTick(const float& dt) override
	{
		float3 d;
		d.z = 0.f;
		d.x = input->IsDown(Defenestrate::Key::A) ? -1.f : input->IsDown(Defenestrate::Key::D) ? 1.f : 0.f;
		d.y = input->IsDown(Defenestrate::Key::S) ? -1.f : input->IsDown(Defenestrate::Key::W) ? 1.f : 0.f;
		d *= dt * 0.5f;

		transform().Translation() += d;
	}

private:
	Behaviour<Transform> transform;
	std::shared_ptr < Defenestrate::Input > input;
};