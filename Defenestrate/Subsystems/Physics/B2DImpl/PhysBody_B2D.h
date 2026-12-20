#pragma once
#include <Defenestrate/Subsystems/Physics/PhysBody.h>
#include "PhysicsSystem_B2D.h"
#include "box2cpp/box2cpp.h"

namespace Defenestrate
{
	class PhysBody_B2D : public PhysBody
	{
		friend class PhysicsSystem_B2D;
	public:
		PhysBody_B2D(const PhysBodyDescription& desc);
		virtual ~PhysBody_B2D() = default;

	public:

		virtual float GetAngularDamping() const final override;
		virtual void SetAngularDamping(const float& ad) final override;

		virtual float GetLinearDamping() const final override;
		virtual void SetLinearDamping(const float& ld) final override;

		virtual float GetAngularVelocity() const final override;
		virtual void SetAngularVelocity(const float& av) final override;

		virtual float2 GetVelocity() const final override;
		virtual void SetVelocity(const float2& v) final override;

		virtual void AddImpulseAngular(const float& i) final override;
		virtual void AddImpulse(const float2& i) final override;
		virtual void AddImpulse(const float2& i, const float2& relPos) final override;

		virtual void AddForce(const float2& f) final override;
		virtual void AddForce(const float2& f, const float2& relPos) final override;

		virtual void AddTorque(const float& t) final override;

		virtual float GetMass() const final override;
		virtual void SetMass(const float& m) final override;

		virtual float2 GetSimPosition() const final override;
		virtual void SetSimPosition(const float2& p, const bool& asForce = false) final override;

		virtual float GetSimRotation() const final override;
		virtual void SetSimRotation(const float& r, const bool& asForce = false) final override;

		virtual void SetContactEventsEnabled(bool enabled) final override;

		virtual void SetGravity(const bool& set) final override;
		virtual bool EffectedByGravity() final override;

		virtual BodyType GetType() const final override;
		virtual void SetType(const BodyType& type) final override;

		virtual void AddColider(const PhysCollider& col) final override;
		virtual std::vector<PhysCollider> GetColliders() const final override;

		virtual void SetRotates(bool v) final override;
		virtual bool Rotates() const final override;
	protected:
		std::shared_ptr<PhysicsSystem_B2D> phys;
		b2::Body body;
		bool eventsEnabled = false;

		struct ShapeComparator { bool operator()(const b2::ShapeRef& a, const b2::ShapeRef& b) const { return a.Handle().index1 < b.Handle().index1; } };
		std::map<b2::ShapeRef, PhysCollider, ShapeComparator> colliders;
	};
}