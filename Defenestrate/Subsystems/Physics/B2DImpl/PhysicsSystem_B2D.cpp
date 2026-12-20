#include "PhysicsSystem_B2D.h"
#include "PhysBody_B2D.h"

namespace Defenestrate
{

	void PhysicsSystem_B2D::Init(const EngineConfig& conf)
	{
		cfg = conf;

		Reset();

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

	void PhysicsSystem_B2D::Reset()
	{
		if (world.IsValid())
		{
			world.Destroy();
		}

		b2::World::Params wp = {};
		wp.enableContinuous = true;
		wp.gravity = { cfg.physicsGravityDir.x, cfg.physicsGravityDir.y };
		world = { wp };
	}

	void PhysicsSystem_B2D::Step(const float& step)
	{
		world.Step(step, cfg.physicsSubSteps);

		auto events = world.GetContactEvents();

		// contact begin
		for (int i = 0; i < events.beginCount; i++)
		{
			auto a = events.beginEvents[i].shapeIdA;
			auto b = events.beginEvents[i].shapeIdB;

			// ensure shapes are valid
			if (!b2Shape_IsValid(a) || !b2Shape_IsValid(b)) continue;

			PhysBody* bodyA = reinterpret_cast<PhysBody*>(b2Body_GetUserData(b2Shape_GetBody(a)));
			PhysBody* bodyB = reinterpret_cast<PhysBody*>(b2Body_GetUserData(b2Shape_GetBody(b)));

			bodyA->onEnterCollision(bodyB);
			bodyB->onEnterCollision(bodyA);
		}

		// contact end
		for (int i = 0; i < events.endCount; i++)
		{
			auto a = events.endEvents[i].shapeIdA;
			auto b = events.endEvents[i].shapeIdB;

			// ensure shapes are valid
			if (!b2Shape_IsValid(a) || !b2Shape_IsValid(b)) continue;

			PhysBody* bodyA = reinterpret_cast<PhysBody*>(b2Body_GetUserData(b2Shape_GetBody(a)));
			PhysBody* bodyB = reinterpret_cast<PhysBody*>(b2Body_GetUserData(b2Shape_GetBody(b)));

			bodyA->onExitCollision(bodyB);
			bodyB->onExitCollision(bodyA);
		}

		// hit
		for (int i = 0; i < events.hitCount; i++)
		{
			auto a = events.hitEvents[i].shapeIdA;
			auto b = events.hitEvents[i].shapeIdB;

			// ensure shapes are valid
			if (!b2Shape_IsValid(a) || !b2Shape_IsValid(b)) continue;

			PhysBody* bodyA = reinterpret_cast<PhysBody*>(b2Body_GetUserData(b2Shape_GetBody(a)));
			PhysBody* bodyB = reinterpret_cast<PhysBody*>(b2Body_GetUserData(b2Shape_GetBody(b)));

			bodyA->onHit(bodyB);
			bodyB->onHit(bodyA);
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