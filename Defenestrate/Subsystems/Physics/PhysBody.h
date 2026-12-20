#pragma once
#include <Defenestrate/common.h>
#include <Defenestrate/types.h>
#include <Defenestrate/Core/Event.h>
#include <unordered_map>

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
		struct dimensions
		{
			// capsule/circle
			float radius;
			// capsule
			float2 centre1;
			//capsile
			float2 centre2;
			// rect
			float2 widthHeight;
		} dimensions;
		float2 offset;
		bool isTrigger;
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
		virtual void SetLinearDamping(const float& ld) = 0;

		virtual float GetAngularVelocity() const = 0;
		virtual void SetAngularVelocity(const float& av) = 0;

		virtual float2 GetVelocity() const = 0;
		virtual void SetVelocity(const float2& v) = 0;

		virtual void AddImpulseAngular(const float& i) = 0;
		virtual void AddImpulse(const float2& i) = 0;
		virtual void AddImpulse(const float2& i, const float2& relPos) = 0;

		virtual void AddForce(const float2& f) = 0;
		virtual void AddForce(const float2& f, const float2& relPos) = 0;

		virtual void AddTorque(const float& t) = 0;

		virtual float GetMass() const = 0;
		virtual void SetMass(const float& m) = 0;

		virtual float2 GetSimPosition() const = 0;
		virtual void SetSimPosition(const float2& p, const bool& asForce = false) = 0;

		virtual float GetSimRotation() const = 0;
		virtual void SetSimRotation(const float& r, const bool& asForce = false) = 0;

		virtual void SetContactEventsEnabled(bool enabled) = 0;

		virtual void SetGravity(const bool& set) = 0;
		virtual bool EffectedByGravity() = 0;

		virtual BodyType GetType() const = 0;
		virtual void SetType(const BodyType& type) = 0;

		virtual void AddColider(const PhysCollider& col) = 0;
		virtual std::vector<PhysCollider> GetColliders() const = 0;

		virtual void SetRotates(bool v) = 0;
		virtual bool Rotates() const = 0;

		void SetUserData(void* d) { userData = d; };
		void* GetUserData() const { return userData; };

	public:
		static OwnedPhysBody MakeBody(const PhysBodyDescription& desc);

	public:
		Event<PhysBody*> onEnterCollision;
		Event<PhysBody*> onExitCollision;
		Event<PhysBody*> onHit;

	protected:
		void* userData = nullptr;
	};
	using OwnedPhysBody = std::unique_ptr<PhysBody>;

	struct PhysBodyDescription
	{
		PhysBody::BodyType bodyType;
	};
}