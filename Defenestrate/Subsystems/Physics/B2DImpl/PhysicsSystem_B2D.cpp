#include "PhysicsSystem_B2D.h"
#include <box2d/box2d.h>

namespace Defenestrate
{

	void PhysicsSystem_B2D::Init(const EngineConfig& conf)
	{
		cfg = conf;

		b2::World::Params wp = {};
		world = { wp };
		world.SetGravity({ 0.f, -9.8f });

		dynamicDefaults.type = b2_dynamicBody;
		dynamicDefaults.enableContactRecycling = false;

		kinematicDefaults.type = b2_kinematicBody;
		kinematicDefaults.enableContactRecycling = true;

		staticDefaults.type = b2_staticBody;
		staticDefaults.enableContactRecycling = true;

		PhysicsSystem::timeStep = conf.physicsTimestep;
	}

	void PhysicsSystem_B2D::ShutDown()
	{
		world.Destroy();
	}

	void PhysicsSystem_B2D::Step(const float& step)
	{
		world.Step(step, cfg.physicsSubSteps);

		auto events = world.GetContactEvents();
		
		for (int i = 0; i < events.beginCount; i++)
		{
			auto a = events.beginEvents[i].shapeIdA;
			auto b = events.beginEvents[i].shapeIdB;

		}
	}

	b2::Body PhysicsSystem_B2D::MakeBody(const PhysBodyDescription& desc)
	{
		b2::Body::Params bParams = {};
		switch (desc.bodyType)
		{
		case PhysBody::STATIC:
			bParams = staticDefaults;
			break;
		case PhysBody::KINEMATIC:
			bParams = kinematicDefaults;
			break;
		case PhysBody::DYNAMIC:
			bParams = dynamicDefaults;
			break;
		}

		return world.CreateBody(b2::OwningHandle, bParams);
	}
}