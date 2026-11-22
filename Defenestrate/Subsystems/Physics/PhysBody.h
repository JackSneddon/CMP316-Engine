#pragma once
#include <Defenestrate/common.h>
#include <Defenestrate/types.h>

namespace Defenestrate
{
	struct PhysBodyDescription; // forward decl
	
	struct PhysCollider
	{
		enum Shape
		{
			RECT = 0,
			CIRCLE = 1,
			CAPSULSE = 2,
		};
		Shape shape;
		uint2 dimensions;
	};

	class PhysBody
	{
		using OwnedPhysBody = std::unique_ptr<PhysBody>;
	public:
		enum BodyType
		{
			STATIC = 0,
			KINEMATIC = 1,
			DYNAMIC = 2
		};
	public:
		virtual ~PhysBody() = default;

		virtual float GetAngularDamping() const = 0;
		virtual void SetAngularDamping(const float& ad) = 0;

		virtual float GetLinearDamping() const = 0;
		virtual void SetLinearDamping(const float& ld) const = 0;

		virtual float GetAngularVelocity() const = 0;
		virtual void SetAngularVelocity(const float& av) = 0;

		virtual float2 GetVelocity() const = 0;
		virtual void SetVelocity(const float2& v) = 0;

		virtual void AddImpulseAngular(const float& i) = 0;
		virtual void AddImpulse(const float2& i) = 0;
		virtual void AddImpulse(const float2& i, const float& relPos) = 0;

		virtual void AddForce(const float2& f) = 0;
		virtual void AddForce(const float2& f, const float& relPos) = 0;

		virtual void AddTorque(const float& t) = 0;

		virtual float GetMass() const = 0;
		virtual void SetMass(const float& m) = 0;

		virtual float2 GetSimPosition() const = 0;
		virtual void SetSimPosition(const float2& p) = 0;

		virtual float GetSimRotation() const = 0;
		virtual void SetSimRotation(const float& r) = 0;

		virtual void SetContactEventsEnabled(bool enabled) = 0;

		virtual BodyType GetType() const = 0;
		virtual void SetType(const BodyType& type) = 0;


	public:
		static OwnedPhysBody MakeBody(const PhysBodyDescription& desc);
	};
	using OwnedPhysBody = std::unique_ptr<PhysBody>;

	struct PhysBodyDescription
	{
		PhysBody::BodyType bodyType;
	};
}