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
		transform = DFS_SCENE->RequireJust<Transform>(entity);
		phys = Defenestrate::Core::serviceLocator.Get<Defenestrate::PhysicsSystem>();

		_this = DFS_SCENE->GetBehaviour<PhysicsBody>(entity);

		MakeBody();

		auto t = transform().Translation();
		body->SetSimPosition({ t.x,t.y }, false);
		body->SetSimRotation(transform().LocalEulerZ(), false);
		lastTransform = transform().Matrix();
	}

	void OnStart() override
	{
		auto t = transform().Translation();
		body->SetSimPosition({ t.x,t.y }, false);
		body->SetSimRotation(transform().LocalEulerZ(), false);
	}

	void OnPhysicsTick(const float& step) override
	{
		if (!transform) return;
		const auto m = transform().Matrix();

		if (lastTransform != m) // if transform moved externally, move body to that position
		{
			const auto t = transform().Translation();
			body->SetSimPosition({ t.x,t.y }, false);
			body->SetSimRotation(transform().LocalEulerZ(), false);
	
		}
		else
		{
			auto sp = body->GetSimPosition();
			transform().SetWorldTranslation({ sp.x,sp.y,transform().Translation().z });
			if(updateRotation) transform().SetEulerZ(body->GetSimRotation());
		}
		

		lastTransform = transform().Matrix();
	}

	void OnDrawEditor() override
	{
		//if (!body)
		//{
		//	ImGui::Text("Set body: ");
		//	bool stylepushed = false;
		//	auto type =
		//	if (bodDesc.bodyType == Defenestrate::PhysBody::STATIC) { ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.73f, 0.15f, 1.00f)); stylepushed = true; }
		//	if (ImGui::Button("Static")) { bodDesc.bodyType = Defenestrate::PhysBody::STATIC;} ImGui::SameLine(); if (stylepushed) { ImGui::PopStyleColor(); stylepushed = false; }
		//	if (bodDesc.bodyType == Defenestrate::PhysBody::KINEMATIC) { ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.73f, 0.15f, 1.00f)); stylepushed = true; }
		//	if (ImGui::Button("Kinematic")) { bodDesc.bodyType = Defenestrate::PhysBody::KINEMATIC; } ImGui::SameLine(); if (stylepushed) { ImGui::PopStyleColor(); stylepushed = false; }
		//	if (bodDesc.bodyType == Defenestrate::PhysBody::DYNAMIC) { ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.73f, 0.15f, 1.00f)); stylepushed = true; }
		//	if (ImGui::Button("Dynamic")) { bodDesc.bodyType = Defenestrate::PhysBody::DYNAMIC; } if (stylepushed) { ImGui::PopStyleColor(); stylepushed = false; }

		//	if (ImGui::Button("Make body")) { MakeBody(); };
		//	return;
		//}

		ImGui::SeparatorText("Body State");
		float t = GetMass();
		float2 t2 = {};
		ImGui::InputFloat("Mass", &t, 0, 0, "%.3f", ImGuiInputTextFlags_ReadOnly);
		t2 = GetVelocity();
		ImGui::InputFloat2("Velocity", (float*)&t2, "%.3f", ImGuiInputTextFlags_ReadOnly);
		t = GetAngularVelocity();
		ImGui::InputFloat("Angular Velocity", &t, 0, 0, "%.3f", ImGuiInputTextFlags_ReadOnly);

		ImGui::SeparatorText("Body Settings");
		t = GetLinearDamping();
		if (ImGui::InputFloat("Linear Damping", &t)) { SetLinearDamping(t); }
		t = GetAngularDamping();
		if (ImGui::InputFloat("Angular Damping", &t)) { SetAngularDamping(t); }

		ImGui::Text("Body type: ");
		bool stylepushed = false;
		auto bType = GetType();
		if (bType == Defenestrate::PhysBody::STATIC) { ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.73f, 0.15f, 1.00f)); stylepushed = true; }
		if (ImGui::Button("Static")) { body->SetType(Defenestrate::PhysBody::STATIC); } ImGui::SameLine(); if(stylepushed){ ImGui::PopStyleColor(); stylepushed = false;}
		if (bType == Defenestrate::PhysBody::KINEMATIC) { ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.73f, 0.15f, 1.00f)); stylepushed = true; }
		if (ImGui::Button("Kinematic")) { body->SetType(Defenestrate::PhysBody::KINEMATIC);} ImGui::SameLine(); if (stylepushed) { ImGui::PopStyleColor(); stylepushed = false;}
		if (bType == Defenestrate::PhysBody::DYNAMIC) { ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.73f, 0.15f, 1.00f)); stylepushed = true; }
		if (ImGui::Button("Dynamic")) {  body->SetType(Defenestrate::PhysBody::DYNAMIC); } if (stylepushed) { ImGui::PopStyleColor(); stylepushed = false;}
		
		bool useGravity = EffectedByGravity();
		if (ImGui::Checkbox("Gravity", &useGravity)) { SetGravity(useGravity); }

		ImGui::CollapsingHeader("Add collider");
		const auto& ls = transform().LocalScaleConst();
		static Defenestrate::PhysCollider stagedDesc = { .dimensions = {.radius = ls.x * 0.5f, .widthHeight = {ls.x, ls.y}} };
		if (stagedDesc.shape == Defenestrate::PhysCollider::RECT) { ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.73f, 0.15f, 1.00f)); stylepushed = true; }
		if (ImGui::Button("Rect")) { stagedDesc.shape = Defenestrate::PhysCollider::RECT; } ImGui::SameLine(); if (stylepushed) { ImGui::PopStyleColor(); stylepushed = false; }
		if (stagedDesc.shape == Defenestrate::PhysCollider::CIRCLE) { ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.73f, 0.15f, 1.00f)); stylepushed = true; }
		if (ImGui::Button("Circle")) { stagedDesc.shape = Defenestrate::PhysCollider::CIRCLE; } ImGui::SameLine(); if (stylepushed) { ImGui::PopStyleColor(); stylepushed = false;}
		if (stagedDesc.shape == Defenestrate::PhysCollider::CAPSULSE) { ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.73f, 0.15f, 1.00f)); stylepushed = true; }
		if (ImGui::Button("Capsule")) { stagedDesc.shape = Defenestrate::PhysCollider::CAPSULSE; }if (stylepushed) { ImGui::PopStyleColor(); stylepushed = false; }

		switch (stagedDesc.shape)
		{
		case Defenestrate::PhysCollider::RECT:
			ImGui::InputFloat2("Width/Height", (float*)&stagedDesc.dimensions.widthHeight);
			break;
		case Defenestrate::PhysCollider::CIRCLE:
			ImGui::InputFloat("Radius", &stagedDesc.dimensions.radius);
			break;
		case Defenestrate::PhysCollider::CAPSULSE:
			ImGui::InputFloat("Radius", &stagedDesc.dimensions.radius);
			ImGui::InputFloat2("Centre A", (float*)&stagedDesc.dimensions.centre1);
			ImGui::InputFloat2("Centre B", (float*)&stagedDesc.dimensions.centre2);
			break;
		}
		ImGui::InputFloat2("Offset/Centre", (float*)&stagedDesc.offset);

		if (ImGui::Button("Make Collider"))
		{
			AddColider(stagedDesc);
			stagedDesc = {};
			const auto& s= transform().LocalScaleConst();
			stagedDesc.dimensions.widthHeight = { s.x,s.y };
			colliders = body->GetColliders();
		}

		ImGui::SeparatorText("Colliders");
		auto* drawList = ImGui::GetWindowDrawList();
		const static float size = 10.f;
		ImVec2 start = ImGui::GetCursorScreenPos();
		start.x += size * 2.5f;
		start.y += size * 2.5f;
		// draw colliders
		for (const auto& c : colliders)
		{
			float2 offset = (c.offset * size) + float2(start.x, start.y);
			switch (c.shape)
			{
			case Defenestrate::PhysCollider::RECT:
				auto half = c.dimensions.widthHeight * 0.5f * size;
				drawList->AddRect(
					{-half.x + offset.x, -half.y + offset.y},
					{ half.x + offset.x, half.y + offset.y },
					ImColor(ImVec4(0.98f, 0.74f, 0.18f, 1.00f)),
					false,
					0,
					2.f
				);
				break;
			case Defenestrate::PhysCollider::CIRCLE:
				drawList->AddCircle(
					{ offset.x, offset.y },
					c.dimensions.radius * size,
					ImColor(ImVec4(0.98f, 0.74f, 0.18f, 1.00f)),
					8,
					2.f,
					0
				);
				break;
			case Defenestrate::PhysCollider::CAPSULSE:
				float2 c1 = c.dimensions.centre1 + offset;
				drawList->AddCircle(
					{ c1.x, c1.y },
					c.dimensions.radius * size,
					ImColor(ImVec4(0.98f, 0.74f, 0.18f, 1.00f)),
					8,
					2.f,
					0
				);
				float2 c2 = c.dimensions.centre2 + offset;
				drawList->AddCircle(
					{ c2.x, c2.y },
					c.dimensions.radius * size,
					ImColor(ImVec4(0.98f, 0.74f, 0.18f, 1.00f)),
					8,
					2.f,
					0
				);
				break;
			}
		}
		// draw object rect
		const auto& s = transform().LocalScaleConst();
		float2 offset = float2(start.x, start.y);
		auto half = float2(s.x, s.y) * 0.5f * size;
		drawList->AddRect(
			{ -half.x + offset.x, -half.y + offset.y },
			{ half.x + offset.x, half.y + offset.y },
			ImColor(ImVec4(0.51f, 0.65f, 0.60f, 1.00f)),
			false,
			0,
			3.f
		);
		ImGui::Dummy({ size * 5.f, size * 5.f });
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

	void SetGravity(const bool& set) { body->SetGravity(set); };
	bool EffectedByGravity() { return body->EffectedByGravity(); };

	Defenestrate::PhysBody::BodyType GetType() const { return body->GetType(); };
	void SetType(const Defenestrate::PhysBody::BodyType& type) { body->SetType(type); };

	void AddColider(const Defenestrate::PhysCollider& col) { colliders.push_back(col); body->AddColider(col); };
	std::vector<Defenestrate::PhysCollider> GetColliders() const { return body->GetColliders(); };

	void SetUpdateRotation(bool v) { updateRotation = v; body->SetRotates(v); };
	bool UpdatesRotation() { return updateRotation; };
private:
	void onBodyEnterCollsion(Defenestrate::PhysBody* other)
	{
		auto h = *reinterpret_cast<Behaviour<PhysicsBody>*>(other->GetUserData());
		if (!h) return;
		onEnterCollision(h);
	}
	void onBodyExitCollsion(Defenestrate::PhysBody* other)
	{
		auto h = *reinterpret_cast<Behaviour<PhysicsBody>*>(other->GetUserData());
		if (!h) return;
		onExitCollision(h);
	}
	void onBodyHit(Defenestrate::PhysBody* other)
	{
		auto h = *reinterpret_cast<Behaviour<PhysicsBody>*>(other->GetUserData());
		if (!h) return;
		onHit(h);
	}

	void MakeBody()
	{
		body = Defenestrate::PhysBody::MakeBody(bodDesc);

		// link this behaviour to the body for collisions
		body->SetUserData(&_this);

		// add any ready colliders
		if (!colliders.empty())
		{
			for (auto& c : colliders) { body->AddColider(c); };
			colliders = GetColliders();
		}

		// lock motion if approparite
		SetUpdateRotation(updateRotation);

		// subscribe to the body events to forward them
		body->onEnterCollision.Subscribe(std::bind(&PhysicsBody::onBodyEnterCollsion, this, std::placeholders::_1));
		body->onExitCollision.Subscribe(std::bind(&PhysicsBody::onBodyExitCollsion, this, std::placeholders::_1));
		body->onHit.Subscribe(std::bind(&PhysicsBody::onBodyHit, this, std::placeholders::_1));
	}
private:
	Behaviour<Transform> transform;
	Behaviour<PhysicsBody> _this;

	std::shared_ptr<Defenestrate::PhysicsSystem> phys;
	std::vector<Defenestrate::PhysCollider> colliders;
	Defenestrate::OwnedPhysBody body;

	Defenestrate::PhysBodyDescription bodDesc = {
			.bodyType = Defenestrate::PhysBody::DYNAMIC
	};

	bool movedLast = false;
	matrix lastTransform;

	bool updateRotation = true;
public:
	Defenestrate::Event<Behaviour<PhysicsBody>> onEnterCollision;
	Defenestrate::Event<Behaviour<PhysicsBody>> onExitCollision;
	Defenestrate::Event<Behaviour<PhysicsBody>> onHit;
public:
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		bodDesc.bodyType = GetType();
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
		Defenestrate::SceneSerializer::Insert(&updateRotation, sizeof(updateRotation), data);


		return data;
	}

	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		// read body desc
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		Defenestrate::SceneSerializer::ReadFrom(&bodDesc, sizeof(bodDesc), data);

		// retrieve colliders
		uint32_t size = 0;
		Defenestrate::SceneSerializer::ReadFrom(&size, sizeof(size), data);
		if (size > 0)
		{
			colliders.resize(size);
			Defenestrate::SceneSerializer::ReadFrom(colliders.data(), sizeof(colliders[0]) * colliders.size(), data);
		}
		Defenestrate::SceneSerializer::ReadFrom(&updateRotation, sizeof(updateRotation), data);

	}
};