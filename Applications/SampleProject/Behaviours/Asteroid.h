#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>
#include "Rendered.h"
#include "Player.h"
#include "Tag.h"

class Asteroid : public Defenestrate::BehaviorBase
{
public:
	Asteroid() = default;
	virtual ~Asteroid()
	{
		OnExit();
	}
	DEFAULT_COPY_MOVE(Asteroid);

public:
	// This function is called when the scene loads or this behaviour is added to an entity
	virtual void OnLoad() override
	{
		// don't do any set up here, since this could be a split asteroid and those are configured by their creator
		auto [t, w, p, tag] = DFS_SCENE->Require<Transform, WindowRep, PhysicsBody, Tag>(entity);
		trans = t;
		win = w;
		body = p;

		tag().tag = Tag::Asteroid;
	}

	// This function is called when play starts
	virtual void OnStart() override
	{
		health = maxHealth;
		float angle = glm::radians((float)(rand() % 360));
		float2 ranDir = {
			sin(angle),
			cos(angle)
		};
		Configure(3, ranDir * 150.f);
		body().onEnterCollision.Subscribe(std::bind(&Asteroid::OnHit, this, std::placeholders::_1));
	}

	// This function is called every frame, where dt is the time since the last frame
	virtual void OnTick(const float& dt)
	{
		if (!body) return;
		const auto dim = DFS_PLATFORM->GetDesktopSize();
		auto ub = DFS_PLATFORM->DesktopToWorldCoords(dim, cam().view, cam().projection);
		auto lb = DFS_PLATFORM->DesktopToWorldCoords({ 0,0 }, cam().view, cam().projection);

		ub.y *= -1.f;
		lb.y *= -1.f;


		auto& p = trans().LocalTranslation();

		// wrap asteroid pos
		if (p.x < lb.x)
		{
			p.x = -p.x - 0.1f;
		}
		else if (p.x > ub.x)
		{
			p.x = -p.x + 0.1f;
		}
		if (p.y < lb.y)
		{
			p.y = -p.y - 0.1f;
		}
		else if (p.y > ub.y)
		{
			p.y = -p.y + 0.1f;
		}

		timeUntillBoost -= dt;
		if (timeUntillBoost <= 0.f)
		{
			timeUntillBoost = (rand() % 25) + 5.f;
			float angle = glm::radians((float)(rand() % 360));
			float2 ranDir = {
				sin(angle),
				cos(angle)
			};

			body().AddImpulse(glm::normalize(ranDir) * 1500.f);
		}
	}

	// This function is called when a window is moved
	// this is called from a seperate thread to the main one
	// when this function is called, the main loop is not executing
	virtual void OnWindowMoved()
	{

	}

	// This function is called every frame before the scene is rendered
	virtual void OnRender() override
	{
		if (!sprite) return;
		// flash when hit
		if (hit)
		{
			hit = false;

			sprite().SetColour({1.f,0.f,0.f,1.f});
		}
		else
		{
			sprite().SetColour({ 1.f,1.f,1.f,1.f });
		}
	}

	// This function is called when this behavior is open in the inspector window, let the user edit values here
	virtual void OnDrawEditor() override
	{
		ImGui::InputInt("Max Health", &maxHealth);
		ImGui::InputInt("Health", &health);
	}

	void OnHit(Behaviour<PhysicsBody> other)
	{
		Behaviour<Tag> t;
		if (DFS_SCENE->TryGetBehaviour<Tag>(other().Owner(), t))
		{
			if(t().tag == Tag::Bullet)
			{
				health--;

				if (health <= 0)
				{
					
					OnDelete();
					return;
				}

				hit = true;
			}
		}
	}

	void Configure(int s, float2 toPlayer)
	{
		size = s;

		maxHealth = size * 3;
		health = maxHealth;

		win().MovedByTransform();
		win().SetWindowSize(smallestSize * size);



		body().AddColider({
			.shape = Defenestrate::PhysCollider::CIRCLE,
			.dimensions = {
				.radius = (float)size,
			},
			.offset = {size, -size},
			.isTrigger = false
			});
		body().SetType(Defenestrate::PhysBody::BodyType::DYNAMIC);
		body().AddImpulse(glm::normalize(toPlayer) * 1500.f);
		body().SetLinearDamping(1.f);

		// visual child
		auto [e, b] = DFS_SCENE->SpawnEntityLoad<Transform, Rendered>("AsteroidVis");
		child = e;
		auto [ct, cr] = b;
		sprite = cr;
		spriteTrans = ct;

		// set visuals
		spriteTrans().SetParent(trans);
		sprite().SetTexture(DFS_RESOURCE_MAN->HandleOf<Defenestrate::Texture>("Asteroid"));
		sprite().SetTransparent(true);
		spriteTrans().LocalScale() = float3(size * 2.f);
		spriteTrans().LocalTranslation() = { size,-size,0.f };

		body().SetUpdateRotation(false);

		for (auto [h, b] : DFS_SCENE->GetBucket<Camera>())
		{
			cam = h;
			break;
		}
	}
	
	void OnDelete()
	{
		if (size == 1) return;
		
		// spawn children
		srand(time(0));
		for (int i = 0; i < size; i++)
		{
			auto [e, b] = DFS_SCENE->SpawnEntityLoad<Asteroid>("Asteroid");
			auto [a] = b;

			float angle = glm::radians((float)(rand() % 360));
			float2 ranDir = {
				sin(angle),
				cos(angle)
			};
			a().trans().LocalTranslation() = trans().LocalTranslationConst();
			a().Configure(size - 1, glm::normalize(ranDir));
		}

		// move
		const auto dim = DFS_PLATFORM->GetDesktopSize();
		auto ub = DFS_PLATFORM->DesktopToWorldCoords(dim, cam().view, cam().projection);
		auto lb = DFS_PLATFORM->DesktopToWorldCoords({ 0,0 }, cam().view, cam().projection);

		trans().LocalTranslation() = {
				lb.x + (rand() % (int)(ub.x - lb.x)),
				lb.y + (rand() % (int)(ub.y - lb.y)),
				0.f
		};

		float angle = glm::radians((float)(rand() % 360));
		float2 ranDir = {
			sin(angle),
			cos(angle)
		};

		body().AddImpulse(glm::normalize(ranDir) * 150.f);
		health = size * 3.f;
	}

	void OnExit() override
	{
		if (!body) return;
		body().onEnterCollision.Unsubscribe(std::bind(&Asteroid::OnHit, this, std::placeholders::_1));
	}

public:
	inline const static float2 smallestSize = { 50.f ,50.f };

	int size = 3;

	int maxHealth = 9;
	int health = maxHealth;
	float timeUntillBoost = 0.f;

	Behaviour<Transform> trans;
	Behaviour<WindowRep> win;
	Behaviour<PhysicsBody> body;

	Defenestrate::Entity child;
	Behaviour<Transform> spriteTrans;
	Behaviour<Rendered> sprite;

	Behaviour<Camera> cam;

	bool hit = false;
public: // serialiation

	// This function is called when this behaviour is getting written to a scene file
	// Serialize your data here
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		Defenestrate::SceneSerializer::Insert(&maxHealth, sizeof(maxHealth), data);
		Defenestrate::SceneSerializer::Insert(&health, sizeof(health), data);
		Defenestrate::SceneSerializer::Insert(&size, sizeof(size), data);
		return data;
	}

	// This function is called when this behaviour is getting loaded from a scene file
	// DeSerialize your data here
	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		Defenestrate::SceneSerializer::ReadFrom(&maxHealth, sizeof(maxHealth), data);
		Defenestrate::SceneSerializer::ReadFrom(&health, sizeof(health), data);
		Defenestrate::SceneSerializer::ReadFrom(&size, sizeof(size), data);
	}

};