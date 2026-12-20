#include "PhysBody_B2D.h"
#include <Defenestrate/Core/Core.h>

namespace Defenestrate
{
	PhysBody_B2D::PhysBody_B2D(const PhysBodyDescription& desc)
	{
		phys = std::reinterpret_pointer_cast<PhysicsSystem_B2D>(Core::serviceLocator.Get<PhysicsSystem>());

		body = phys->MakeBody(desc);
		body.SetUserData(this);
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
		return body.GetAngularDamping();
	}
	void PhysBody_B2D::SetAngularDamping(const float& ad)
	{
		body.SetAngularDamping(ad);
	}
	float PhysBody_B2D::GetLinearDamping() const
	{
		return body.GetLinearDamping();
	}
	void PhysBody_B2D::SetLinearDamping(const float& ld)
	{
		body.SetLinearDamping(ld);
	}
	float PhysBody_B2D::GetAngularVelocity() const
	{
		return body.GetAngularVelocity();
	}
	void PhysBody_B2D::SetAngularVelocity(const float& av)
	{
		body.SetAngularVelocity(av);
	}
	float2 PhysBody_B2D::GetVelocity() const
	{
		auto v = body.GetLinearVelocity();
		return { v.x,v.y };
	}
	void PhysBody_B2D::SetVelocity(const float2& v)
	{
		body.SetLinearVelocity({ v.x,v.y });
	}
	void PhysBody_B2D::AddImpulseAngular(const float& i)
	{
		body.ApplyAngularImpulse(i, true);
	}
	void PhysBody_B2D::AddImpulse(const float2& i)
	{
		body.ApplyLinearImpulseToCenter({ i.x,i.y }, true);
	}
	void PhysBody_B2D::AddImpulse(const float2& i, const float2& relPos)
	{
		body.ApplyLinearImpulse({ i.x,i.y }, { relPos.x, relPos.y }, true);
	}
	void PhysBody_B2D::AddForce(const float2& f)
	{
		body.ApplyForceToCenter({ f.x,f.y }, true);
	}
	void PhysBody_B2D::AddForce(const float2& f, const float2& relPos)
	{
		body.ApplyForce({ f.x,f.y }, { relPos.x,relPos.y }, true);
	}
	void PhysBody_B2D::AddTorque(const float& t)
	{
		body.ApplyTorque(t, true);
	}
	float PhysBody_B2D::GetMass() const
	{
		return body.GetMass();
	}
	void PhysBody_B2D::SetMass(const float& m)
	{
		auto md = body.GetMassData();
		md.mass = m;
		body.SetMassData(md);
	}
	float2 PhysBody_B2D::GetSimPosition() const
	{
		auto p = body.GetPosition();
		return { p.x,p.y };
	}
	void PhysBody_B2D::SetSimPosition(const float2& p, const bool& asForce)
	{
		auto t = body.GetTransform();
		t.p = { p.x,p.y };

		body.SetAwake(true);

		if (asForce)
		{
			body.SetTargetTransform(t, PhysicsSystem::GetTimestep(), true);
		}
		else
		{
			body.SetTransform(t.p, t.q);
		}
		
		body.SetAwake(true);
	}
	float PhysBody_B2D::GetSimRotation() const
	{
		return b2Rot_GetAngle(body.GetRotation());
	}
	void PhysBody_B2D::SetSimRotation(const float& r, const bool& asForce)
	{
		auto t = body.GetTransform();
		t.q = b2MakeRot(r);
		body.SetAwake(true);

		if (asForce)
		{
			body.SetTargetTransform(t, PhysicsSystem::GetTimestep(), true);
		}
		else
		{
			body.SetTransform(t.p, t.q);
		}

		body.SetAwake(true);
	}
	void PhysBody_B2D::SetContactEventsEnabled(bool enabled)
	{
		body.EnableContactEvents(enabled);
		body.EnableHitEvents(enabled);
		eventsEnabled = enabled;
	}
	void PhysBody_B2D::SetGravity(const bool& set)
	{
		body.SetGravityScale(set ? 1.f : 0.f);
	}
	bool PhysBody_B2D::EffectedByGravity()
	{
		return body.GetGravityScale() > 0.f;
	}
	PhysBody::BodyType PhysBody_B2D::GetType() const
	{
		switch (body.GetType())
		{
		case b2_staticBody: return PhysBody::STATIC;
		case b2_kinematicBody: return PhysBody::KINEMATIC;
		case b2_dynamicBody: return PhysBody::DYNAMIC;
		default : return PhysBody::STATIC;
		}
	}
	void PhysBody_B2D::SetType(const BodyType& type)
	{
		switch(type)
		{
		case STATIC: return body.SetType(b2_staticBody); break;
		case KINEMATIC: return body.SetType(b2_kinematicBody); break;
		case DYNAMIC: return body.SetType(b2_dynamicBody); break;
		}
	}
	void PhysBody_B2D::AddColider(const PhysCollider& col)
	{
		b2::Shape::Params p = {};
		p.isSensor = col.isTrigger;
		p.enableContactEvents = true;
		p.enableHitEvents = true;
		p.enableSensorEvents = true;

		switch (col.shape)
		{
		case PhysCollider::RECT:
			colliders[body.CreateShape(b2::DestroyWithParent, p, b2MakeOffsetBox(col.dimensions.widthHeight.x * .5f, col.dimensions.widthHeight.y * .5f, { col.offset.x, col.offset.y }, b2Rot_identity))] = col;
			break;
		case PhysCollider::CIRCLE:
			colliders[body.CreateShape(b2::DestroyWithParent, p, b2Circle{ .center = {col.offset.x, col.offset.y}, .radius = col.dimensions.radius})] = col;
			break;
		case PhysCollider::CAPSULSE:
			colliders[body.CreateShape(b2::DestroyWithParent, p, b2Capsule{ .center1 = {col.dimensions.centre1.x + col.offset.x, col.dimensions.centre1.y + col.offset.y}, .center2 = {col.dimensions.centre2.x + col.offset.x, col.dimensions.centre2.y + col.offset.y}, .radius = col.dimensions.radius })] = col;
			break;
		}
	}
	std::vector<PhysCollider> PhysBody_B2D::GetColliders() const
	{
		std::vector<PhysCollider> cols;
		cols.reserve(colliders.size());
		for (auto& [bCol, col] : colliders)
		{
			cols.push_back(col);
		}
		return cols;
	}
	void PhysBody_B2D::SetRotates(bool v)
	{
		body.SetMotionLocks({ .angularZ = true });
	}
	bool PhysBody_B2D::Rotates() const
	{
		return body.GetMotionLocks().angularZ;
	}
}