#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>
#include "Tag.h"
#include "Rendered.h"

class Bullet : public Defenestrate::BehaviorBase
{
public:
	Bullet() = default;
	virtual ~Bullet()
	{
		OnExit();
	}
	DEFAULT_COPY_MOVE(Bullet);

public:
	// This function is called when the scene loads or this behaviour is added to an entity
	virtual void OnLoad() override
	{
		auto [t, w, bd, tag] = DFS_SCENE->Require<Transform, WindowRep, PhysicsBody, Tag>(entity);
		trans = t;
		win = w;
		body = bd;
		tag().tag = Tag::Bullet;

		body().AddColider({
			.shape = Defenestrate::PhysCollider::CIRCLE,
			.dimensions = {
				.radius = 1.f,
			},
			.offset = {},
			.isTrigger = false
			});
		body().SetType(Defenestrate::PhysBody::BodyType::DYNAMIC);

		w().SetWindowSize({ 25,25 });
		w().MakeWindow();
		w().MovedByTransform();

		// visual bullet child
		{
			auto [ce, cbvs] = DFS_SCENE->SpawnEntityLoad<Transform, Rendered>("BulletVisual");
			auto [tc, r] = cbvs;

			child = ce;
			spriteTrans = tc;
			sprite = r;


			spriteTrans().SetParent(trans);
			spriteTrans().LocalTranslation() = { 0.5f, -0.5f, 1.f };
			spriteTrans().LocalScale() = { 0.5f,0.5f,1.f };


			sprite().SetColour({ 1.f,1.f,1.f,1.f });
			sprite().SetTransform(spriteTrans);
		}
	}

	// This function is called every frame, where dt is the time since the last frame
	virtual void OnTick(const float& dt)
	{
		if (!body || !cam) return;

		const auto dim = DFS_PLATFORM->GetDesktopSize();
		auto ub = DFS_PLATFORM->DesktopToWorldCoords(dim, cam().view, cam().projection);
		auto lb = DFS_PLATFORM->DesktopToWorldCoords({ 0,0 }, cam().view, cam().projection);

		ub.y *= -1.f;
		lb.y *= -1.f;

		prevV = body().GetVelocity();


		auto& p = trans().LocalTranslation();

		// wrap asteroid pos
		if (p.x < lb.x)
		{
			p.x = -p.x - 0.1f;
			moved = true;
		}
		else if (p.x > ub.x)
		{
			p.x = -p.x + 0.1f;
			moved = true;
		}
		if (p.y < lb.y)
		{
			p.y = -p.y - 0.1f;
			moved = true;
		}
		else if (p.y > ub.y)
		{
			p.y = -p.y + 0.1f;
			moved = true;
		}
	}

	// This function is called when a window is moved
	// this is called from a seperate thread to the main one
	// when this function is called, the main loop is not executing
	virtual void OnWindowMoved()
	{

	}

	// This function is called every physics tick, where step is the fixed physics timestep
	virtual void OnPhysicsTick(const float& step)
	{
		// update if velocity wrap last frame
		if (moved) { body().SetVelocity(prevV); moved = false; }
	}


	// This function is called when the scene exits play
	virtual void OnExit() override
	{
		if (!body) return;
		DFS_SCENE->Destroy(child);
	}

public:

	bool moved = false;
	float2 prevV;

	Behaviour<Transform> trans;
	Behaviour<WindowRep> win;
	Behaviour<PhysicsBody> body;

	Defenestrate::Entity child;
	Behaviour<Transform> spriteTrans;
	Behaviour<Rendered> sprite;

	Behaviour<Camera> cam;

	bool hit = false;
	bool spawnBullet = false;
public: // serialiation

	// This function is called when this behaviour is getting written to a scene file
	// Serialize your data here
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		//Defenestrate::SceneSerializer::Insert(&maxHealth, sizeof(maxHealth), data);
		//Defenestrate::SceneSerializer::Insert(&health, sizeof(health), data);
		//Defenestrate::SceneSerializer::Insert(&shootForce, sizeof(shootForce), data);
		//Defenestrate::SceneSerializer::Insert(&moveSpeed, sizeof(moveSpeed), data);
		return data;
	}

	// This function is called when this behaviour is getting loaded from a scene file
	// DeSerialize your data here
	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		//Defenestrate::SceneSerializer::ReadFrom(&maxHealth, sizeof(maxHealth), data);
		//Defenestrate::SceneSerializer::ReadFrom(&health, sizeof(health), data);
		//Defenestrate::SceneSerializer::ReadFrom(&shootForce, sizeof(shootForce), data);
		//Defenestrate::SceneSerializer::ReadFrom(&moveSpeed, sizeof(moveSpeed), data);
	}

};