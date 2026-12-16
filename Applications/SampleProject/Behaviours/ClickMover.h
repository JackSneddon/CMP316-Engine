#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>
#include "Rendered.h"

class ClickMover : public Defenestrate::BehaviorBase
{
public:
	ClickMover() = default;
	virtual ~ClickMover() = default;
	DEFAULT_COPY_MOVE(ClickMover);

public: 
	// This function is called when the scene loads or this behaviour is added to an entity
	virtual void OnLoad() override
	{
		auto [t, pb, r] = DFS_SCENE->Require<Transform, PhysicsBody, Rendered>(entity);
		transform = t;
		body = pb;
		sprite = r;

		for (auto& [handle, behaviour] : DFS_SCENE->GetBucket<Camera>())
		{
			cam = handle;
			break;
		}

		DFS_INPUT->onLeftClick.Subscribe(std::bind(&ClickMover::ApplyForce, this));
	}

	void ApplyForce()
	{
		float2 mousePos = DFS_PLATFORM->DesktopToWorldCoords(DFS_INPUT->MousePos(), cam().view, cam().projection);
		float2 direction = glm::normalize(mousePos - float2(transform().Translation()));
		body().AddForce(direction * 500.f);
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
		DFS_INPUT->onLeftClick.Unsubscribe(std::bind(&ClickMover::ApplyForce, this));
	}

private:
	Behaviour<Transform> transform;
	Behaviour<PhysicsBody> body;
	Behaviour<Rendered> sprite;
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