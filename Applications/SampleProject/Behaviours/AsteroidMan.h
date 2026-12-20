#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>
#include "Asteroid.h"

class AsteroidMan : public Defenestrate::BehaviorBase
{
public:
	AsteroidMan() = default;
	virtual ~AsteroidMan() = default;
	DEFAULT_COPY_MOVE(AsteroidMan);

public:
	virtual void OnLoad() override
	{
		timeSinceLast = timeBetween;

		
		for (auto [h, b] : DFS_SCENE->GetBucket<Camera>())
		{
			cam = h;
			break;
		}
		if (!cam) DFS_DEBUG("Man couldnt cam");
	}

	virtual void OnStart() override
	{
		timeSinceLast = timeBetween;


		for (auto [h, b] : DFS_SCENE->GetBucket<Camera>())
		{
			cam = h;
			break;
		}
		if (!cam) DFS_DEBUG("Man couldnt cam");
	}

	virtual void OnTick(const float& dt)override
	{
		const auto dim = DFS_PLATFORM->GetDesktopSize();

		timeSinceLast -= dt;
		if (timeSinceLast <= 0.f)
		{
			timeSinceLast = timeBetween;
			Spawn({
				rand() % dim.x,
				rand() % dim.y,
				0.f
				});
		}

		return;
		auto ub = DFS_PLATFORM->DesktopToWorldCoords(dim, cam().view, cam().projection);
		auto lb = DFS_PLATFORM->DesktopToWorldCoords({0,0}, cam().view, cam().projection);

		for (auto a : asteroids)
		{
			auto& p = a().trans().LocalTranslation();
			auto size = a().smallestSize * a().size;

			// wrap asteroid pos
			if (p.x < lb.x)
			{
				p.x = ub.x - 1.f;
			} 
			else if (p.x > ub.x)
			{
				p.x = lb.x + 1.f;
			}

			if (p.y < lb.y)
			{
				p.y = ub.y - 1.f;
			}
			else if (p.y > ub.y)
			{
				p.y = lb.y + 1.f;
			}
		}
	}

	// This function is called when this behavior is open in the inspector window, let the user edit values here
	virtual void OnDrawEditor() override
	{
		if (ImGui::Button("Spawn new asteroid"))
		{
			Spawn({});
		}

		ImGui::InputFloat("Time between spawns", &timeBetween);
	}

	void Spawn(float3 pos)
	{
		// find player vector
		float2 toPlayer;
		for (auto [h, b] : DFS_SCENE->GetBucket<Player>())
		{
			auto p = DFS_SCENE->GetBehaviour<Transform>(b->Owner())().LocalTranslation();
			toPlayer = {
				p.x - pos.x,
				p.y - pos.y
			};
			break;
		}

		auto [e, b] = DFS_SCENE->SpawnEntityLoad<Asteroid, Transform>("Asteroid");
		auto [a, t] = b;
		t().LocalTranslation() = pos;
		a().Configure(3, toPlayer);

		asteroids.push_back(a);
	}

private:
	Behaviour<Camera> cam;
	std::vector<Behaviour<Asteroid>> asteroids;
	float timeSinceLast = 0.f;
	float timeBetween = 10.f;
public: // serialiation

	// This function is called when this behaviour is getting written to a scene file
	// Serialize your data here
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		Defenestrate::SceneSerializer::Insert(&timeBetween, sizeof(timeBetween), data);
		return data;
	}

	// This function is called when this behaviour is getting loaded from a scene file
	// DeSerialize your data here
	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		Defenestrate::SceneSerializer::ReadFrom(&timeBetween, sizeof(timeBetween), data);
	}

};