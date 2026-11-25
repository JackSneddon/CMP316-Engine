#pragma once
#include <Defenestrate/Subsystems/Physics/PhysicsSystem.h>
#include <Defenestrate/Subsystems/Physics/PhysBody.h>
#include "box2cpp/box2cpp.h"


namespace Defenestrate
{
	class PhysicsSystem_B2D : public PhysicsSystem
	{
	public:
		PhysicsSystem_B2D() = default;
		virtual ~PhysicsSystem_B2D() = default;
		DISABLE_COPY_MOVE(PhysicsSystem_B2D)
	public:

		virtual void Init(const EngineConfig& conf) final override;
		virtual void ShutDown() final override;

		virtual void Reset() final override;
		virtual void Step(const float& step) final override;

		b2::Body MakeBody(const PhysBodyDescription& desc);

	protected:
		b2::World world;

		b2::Body::Params dynamicDefaults;
		b2::Body::Params kinematicDefaults;
		b2::Body::Params staticDefaults;

		EngineConfig cfg;
	};
}