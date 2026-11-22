#include "PhysicsSystem_B2D.h"
#include "box2cpp/box2cpp.h"

namespace Defenestrate
{
	struct PhysicsSystem_B2D::Impl
	{
		b2::World world;

		b2::Body::Params dynamicDefaults;
		b2::Body::Params kinematicDefaults;
		b2::Body::Params staticDefaults;
	};

	PhysicsSystem_B2D::PhysicsSystem_B2D() : impl(std::make_unique<Impl>())
	{
	}

	PhysicsSystem_B2D::~PhysicsSystem_B2D()
	{
	}

	void PhysicsSystem_B2D::Init(const EngineConfig& conf)
	{
		cfg = conf;

		b2::World::Params wp = {};
		impl->world = { wp };

		impl->dynamicDefaults.type = b2_dynamicBody;
		impl->kinematicDefaults.type = b2_kinematicBody;
		impl->staticDefaults.type = b2_staticBody;

		b2::Body
	}

	void PhysicsSystem_B2D::ShutDown()
	{
		impl->world.Destroy();
	}

	void PhysicsSystem_B2D::Step(const float& step)
	{
		impl->world.Step(step, cfg.physicsSubSteps);
	}

}