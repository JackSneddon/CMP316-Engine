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
		if(!body) body = Defenestrate::PhysBody::MakeBody(bodDesc); 
		transform().OnDirtied.Subscribe([this]() {this->transformUpdated = true;});

		auto t = transform().Translation();
		body->SetSimPosition({ t.x,t.y }, false);
		body->SetSimRotation(transform().LocalEulerZ(), false);

		//prevTransform = transform().Matrix();
	}

	void OnPhysicsTick(const float& step) override
	{
		if (transformUpdated) // if transform moved, move body to that position
		{
			/*body->SetVelocity({});
			body->SetAngularVelocity(0.f);*/

			auto t = transform().Translation();
			body->SetSimPosition({ t.x,t.y }, bodDesc.bodyType == Defenestrate::PhysBody::DYNAMIC);
			body->SetSimRotation(transform().LocalEulerZ(), bodDesc.bodyType == Defenestrate::PhysBody::DYNAMIC);
		}
		else if(bodDesc.bodyType != Defenestrate::PhysBody::STATIC)
		{
			auto sp = body->GetSimPosition();
			transform().SetWorldTranslation({sp.x,sp.y,transform().Translation().z});
			transform().SetEulerZ(body->GetSimRotation());
		}

		transformUpdated = false;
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

		//float m = GetMass();
		//if (ImGui::InputFloat("Mass", &m)) { SetMass(m); };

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
	bool transformUpdated = false;

	std::shared_ptr<Defenestrate::PhysicsSystem> phys;
	Defenestrate::OwnedPhysBody body;

	Defenestrate::PhysBodyDescription bodDesc = {
		.bodyType = Defenestrate::PhysBody::STATIC
	};
public:
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		Defenestrate::SceneSerializer::Insert(&bodDesc, sizeof(bodDesc), data);
		if (body)
		{
			auto cols = GetColliders();
			uint32_t size = cols.size();
			Defenestrate::SceneSerializer::Insert(&size, sizeof(size), data);
			Defenestrate::SceneSerializer::Insert(cols.data(), sizeof(cols[0]) * size, data);
		}
		else {
			uint32_t size =0;
			Defenestrate::SceneSerializer::Insert(&size, sizeof(size), data);
		}


		return data;
	}

	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		// read body desc
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		Defenestrate::SceneSerializer::ReadFrom(&bodDesc, sizeof(bodDesc), data);

		// make body so other data can be read in to it
		body = Defenestrate::PhysBody::MakeBody(bodDesc);


		// retrieve colliders
		uint32_t size = 0;
		Defenestrate::SceneSerializer::ReadFrom(&size, sizeof(size), data);
		if (size > 0)
		{
			std::vector<Defenestrate::PhysCollider> cols; cols.resize(size);
			Defenestrate::SceneSerializer::ReadFrom(cols.data(), sizeof(cols[0]) * cols.size(), data);

			// add colliders to body
			for (auto& c : cols) { AddColider(c); };
		}
	}
};