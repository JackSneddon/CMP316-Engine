#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>

#include "Rendered.h"

class BallSpawner : public Defenestrate::BehaviorBase
{
public:
	BallSpawner() = default;
	virtual ~BallSpawner()
	{
		OnExit();
	}
	DEFAULT_COPY_MOVE(BallSpawner);

public:
	// This function is called when the scene loads or this behaviour is added to an entity
	virtual void OnLoad() override
	{
		for (auto [h, b] : DFS_SCENE->GetBucket<Camera>())
		{
			cam = h;
			break;
		}

		DFS_INPUT->onLeftClick.Subscribe(std::bind(&BallSpawner::Spawn, this));
	}

	void Spawn()
	{
		float2 mp = DFS_PLATFORM->DesktopToWorldCoords(DFS_INPUT->MousePos(), cam().view, cam().projection);
		auto [e, bvs] = DFS_SCENE->SpawnEntityLoad<Transform, PhysicsBody, Rendered>("Ball");
		auto [t, b, r] = bvs;

		b().AddColider({
			.shape = Defenestrate::PhysCollider::CIRCLE,
			.dimensions = {
				.radius = 1.f,
			},
			.offset = {},
			.isTrigger = false
			});
		b().SetType(Defenestrate::PhysBody::BodyType::DYNAMIC);

		t().LocalTranslation() = float3(mp, 0.f);
		t().LocalScale() = float3(2.f, 2.f, 2.f);

		r().SetColour({ 1.f,1.f,1.f,1.f });
		r().SetTransform(t);


		//b().SetVelocity({});
		b().AddForce({ 0.f,1.f});

	}

	// This function is called when play starts
	virtual void OnStart() override
	{

	}

	// This function is called every frame, where dt is the time since the last frame
	virtual void OnTick(const float& dt)
	{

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

	}

	// This function is called every frame before the scene is rendered
	virtual void OnRender() override
	{

	}

	// This function is called every frame, put Dear ImGUI draw calls here
	virtual void OnDrawUI()
	{

	}

	// This function is called when this behavior is open in the inspector window, let the user edit values here
	virtual void OnDrawEditor() override
	{

	}

	// This function is called when the scene exits play
	virtual void OnExit() override
	{
		DFS_INPUT->onLeftClick.Unsubscribe(std::bind(&BallSpawner::Spawn, this));
	}

private:
	Behaviour<Camera> cam;

public: // serialiation

	// This function is called when this behaviour is getting written to a scene file
	// Serialize your data here
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		//Defenestrate::SceneSerializer::Insert(message, 32, data);
		return data;
	}

	// This function is called when this behaviour is getting loaded from a scene file
	// DeSerialize your data here
	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		//Defenestrate::SceneSerializer::ReadFrom(message, 32, data);
	}

};