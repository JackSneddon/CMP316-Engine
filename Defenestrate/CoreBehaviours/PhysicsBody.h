#pragma once
#include "Transform.h"
#include <Defenestrate/Defenestrate.h>

class PhysicsBody : public Defenestrate::BehaviorBase
{
public:
	PhysicsBody() = default;
	virtual ~PhysicsBody() = default;
	DEFAULT_COPY_MOVE(PhysicsBody)

public:
	void OnLoad() override
	{
		transform = scene->GetBehaviour<Transform>(entity);
		phys = Defenestrate::Core::serviceLocator.Get<Defenestrate::PhysicsSystem>();
	}

	void OnStart() override
	{
		body = Defenestrate::PhysBody::MakeBody(bodDesc);
		prevTransform = transform().Matrix();
	}

	void OnPhysicsTick(const float& step)
	{
		if (prevTransform != transform().Matrix()) // if transform moved, move body to that position
		{
			prevTransform = transform().Matrix();

			auto t = transform().Translation();
			body->SetSimPosition({ t.x,t.y }, bodDesc.bodyType == Defenestrate::PhysBody::DYNAMIC);
			//body->SetSimRotation(transform().LocalEulerZ(), bodDesc.bodyType == Defenestrate::PhysBody::DYNAMIC);
		}
		else if(bodDesc.bodyType != Defenestrate::PhysBody::STATIC)
		{
			auto t = transform().LocalTranslation();
			auto sp = body->GetSimPosition();
			t.x = sp.x;
			t.y = sp.y;
			transform().SetEulerZ(body->GetSimRotation());
		}
	}

	void OnDrawEditor() override
	{
		if (!body)
		{
			ImGui::Text("Set body: ");
			if (ImGui::Button("Static")) { bodDesc.bodyType = Defenestrate::PhysBody::STATIC; } ImGui::SameLine();
			if (ImGui::Button("Kinematic")) { bodDesc.bodyType = Defenestrate::PhysBody::KINEMATIC; } ImGui::SameLine();
			if (ImGui::Button("Dynamic")) { bodDesc.bodyType = Defenestrate::PhysBody::DYNAMIC; }

			if (ImGui::Button("Make body")) { body = Defenestrate::PhysBody::MakeBody(bodDesc); };
			return;
		}

		float m = GetMass();
		if (ImGui::InputFloat("Mass", &m)) { SetMass(m); };

		if (ImGui::Button("Add box"))
		{
			Defenestrate::PhysCollider bc = {
				.shape = Defenestrate::PhysCollider::RECT,
				.isTrigger = false
			};
			bc.dimensions.widthHeight = { transform().LocalScale().x, transform().LocalScale().y };
			AddColider(bc);
		}
	}
public:
	
	float GetAngularDamping() const { return body->GetAngularDamping(); };
	void SetAngularDamping(const float& ad) { body->SetAngularDamping(ad); };

	float GetLinearDamping() const { return body->GetLinearDamping(); };
	void SetLinearDamping(const float& ld) { body->SetLinearDamping(ld); };

	float GetAngularVelocity() const { return body->GetAngularVelocity(); };
	void SetAngularVelocity(const float& av) { body->SetAngularVelocity(av); };

	float2 GetVelocity() const { return body->GetVelocity(); };
	void SetVelocity(const float2& v) { body->SetVelocity(v); };

	void AddImpulseAngular(const float& i) { body->AddImpulseAngular(i); };
	void AddImpulse(const float2& i) { body->AddImpulse(i); };
	void AddImpulse(const float2& i, const float2& relPos) { body->AddImpulse(i, relPos); };

	void AddForce(const float2& f) { body->AddForce(f); };
	void AddForce(const float2& f, const float2& relPos) { body->AddForce(f, relPos); };

	void AddTorque(const float& t) { body->AddTorque(t); };

	float GetMass() const { return body->GetMass(); };
	void SetMass(const float& m) { body->SetMass(m); };

	void SetContactEventsEnabled(bool enabled) { body->SetContactEventsEnabled(enabled); };

	Defenestrate::PhysBody::BodyType GetType() const { return body->GetType(); };
	void SetType(const Defenestrate::PhysBody::BodyType& type) { body->SetType(type); };

	void AddColider(const Defenestrate::PhysCollider& col, const float2& relPos = float2(0.f,0.f)) { body->AddColider(col, relPos); };
	std::vector<Defenestrate::PhysCollider> GetColliders() const { return body->GetColliders(); };

private:
	Behaviour<Transform> transform;
	matrix prevTransform;

	std::shared_ptr<Defenestrate::PhysicsSystem> phys;
	Defenestrate::OwnedPhysBody body;

	Defenestrate::PhysBodyDescription bodDesc = {
		.bodyType = Defenestrate::PhysBody::STATIC
	};
public:
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		
		return data;
	}

	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		
	}
};