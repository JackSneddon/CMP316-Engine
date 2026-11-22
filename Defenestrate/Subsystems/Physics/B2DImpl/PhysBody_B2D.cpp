#include "PhysBody_B2D.h"
#include <Defenestrate/Core/Core.h>

namespace Defenestrate
{
	PhysBody_B2D::PhysBody_B2D(const PhysBodyDescription& desc)
	{
		phys = std::reinterpret_pointer_cast<PhysicsSystem_B2D>(Core::serviceLocator.Get<PhysicsSystem>());

		body = phys->MakeBody(desc);
		switch (desc.bodyType)
		{
		case PhysBody::STATIC:
			SetContactEventsEnabled(false);
			break;
		case PhysBody::KINEMATIC:
			SetContactEventsEnabled(true);
			break;
		case PhysBody::DYNAMIC:
			SetContactEventsEnabled(true);
			break;
		}
	}
	float PhysBody_B2D::GetAngularDamping() const
	{
		return 0.0f;
	}
	void PhysBody_B2D::SetAngularDamping(const float& ad)
	{
	}
	float PhysBody_B2D::GetLinearDamping() const
	{
		return 0.0f;
	}
	void PhysBody_B2D::SetLinearDamping(const float& ld) const
	{
	}
	float PhysBody_B2D::GetAngularVelocity() const
	{
		return 0.0f;
	}
	void PhysBody_B2D::SetAngularVelocity(const float& av)
	{
	}
	float2 PhysBody_B2D::GetVelocity() const
	{
		return float2();
	}
	void PhysBody_B2D::SetVelocity(const float2& v)
	{
	}
	void PhysBody_B2D::AddImpulseAngular(const float& i)
	{
	}
	void PhysBody_B2D::AddImpulse(const float2& i)
	{
	}
	void PhysBody_B2D::AddImpulse(const float2& i, const float& relPos)
	{
	}
	void PhysBody_B2D::AddForce(const float2& f)
	{
	}
	void PhysBody_B2D::AddForce(const float2& f, const float& relPos)
	{
	}
	void PhysBody_B2D::AddTorque(const float& t)
	{
	}
	float PhysBody_B2D::GetMass() const
	{
		return 0.0f;
	}
	void PhysBody_B2D::SetMass(const float& m)
	{
	}
	float2 PhysBody_B2D::GetSimPosition() const
	{
		return float2();
	}
	void PhysBody_B2D::SetSimPosition(const float2& p)
	{
	}
	float PhysBody_B2D::GetSimRotation() const
	{
		return 0.0f;
	}
	void PhysBody_B2D::SetSimRotation(const float& r)
	{
	}
	void PhysBody_B2D::SetContactEventsEnabled(bool enabled)
	{
	}
	PhysBody::BodyType PhysBody_B2D::GetType() const
	{
		return BodyType();
	}
	void PhysBody_B2D::SetType(const BodyType& type)
	{
	}
}