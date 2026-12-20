#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>

class Player : public Defenestrate::BehaviorBase
{
public:
	Player() = default;
	virtual ~Player()
	{
		OnExit();
	}
	DEFAULT_COPY_MOVE(Player);

public:
	// This function is called when the scene loads or this behaviour is added to an entity
	virtual void OnLoad() override
	{
		auto [t, w, bd, tag, c] = DFS_SCENE->Require<Transform, WindowRep, PhysicsBody, Tag, Camera>(entity);
		trans = t;
		win = w;
		body = bd;
		cam = c;
		tag().tag = Tag::Player;

		body().AddColider({
			.shape = Defenestrate::PhysCollider::CIRCLE,
			.dimensions = {
				.radius = 1.5f,
			},
			.offset = {},
			.isTrigger = false
			});
		body().SetType(Defenestrate::PhysBody::BodyType::DYNAMIC);

		body().onEnterCollision.Subscribe(std::bind(&Player::OnHit, this, std::placeholders::_1));
		DFS_INPUT->SubscribeToKeypress(Defenestrate::Key::SPACE, std::bind(&Player::Shoot, this));
	}

	// This function is called when play starts
	virtual void OnStart() override
	{
		// visual child
		auto [e, b] = DFS_SCENE->SpawnEntityLoad<Transform, Rendered>("PlayerVis");
		child = e;
		auto [ct, cr] = b;
		sprite = cr;
		spriteTrans = ct;

		// set visuals
		ct().SetParent(trans);
		sprite().SetTexture(DFS_RESOURCE_MAN->HandleOf<Defenestrate::Texture>("mudDauber"));

		win().SetWindowSize({ 50,50 });
		win().MakeWindow();
		win().MovedByTransform();

		spriteTrans().LocalScale() = { 3.f,3.f,1.f };
		spriteTrans().LocalTranslation() = { 1.f, -1.f, 0.f };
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
		float2 f = { 0.f, 0.f };

		f += DFS_INPUT->IsDown(Defenestrate::Key::W) ? float2(0.f, 1.f) : float2(0.f, 0.f);
		f += DFS_INPUT->IsDown(Defenestrate::Key::S) ? float2(0.f, -1.f) : float2(0.f, 0.f);
		f += DFS_INPUT->IsDown(Defenestrate::Key::A) ? float2(-1.f, 0.f) : float2(0.f, 0.f);
		f += DFS_INPUT->IsDown(Defenestrate::Key::D) ? float2(1.f, 0.f) : float2( 0.f, 0.f );

		glm::normalize(f);
		body().AddForce(f * moveSpeed);
	}

	// This function is called every frame before the scene is rendered
	virtual void OnRender() override
	{
		if (!sprite) return;

		// flash when hit
		if (hit)
		{
			hit = false;

			sprite().SetColour({ 1.f,0.f,0.f,1.f });
		}
		else
		{
			sprite().SetColour({ 1.f,1.f,1.f,1.f });
		}
	}

	// This function is called every frame, put Dear ImGUI draw calls here
	virtual void OnDrawUI()
	{
		ImGui::Begin("Player Stats");
		ImGui::Text("Health: %i / %i", health, maxHealth);
		ImGui::End();
	}

	// This function is called when this behavior is open in the inspector window, let the user edit values here
	virtual void OnDrawEditor() override
	{
		ImGui::InputInt("Max Health", &maxHealth);
		ImGui::InputInt("Health", &health);
		ImGui::InputFloat("Shoot", &shootForce);
		ImGui::InputFloat("Move", &moveSpeed);
	}

	void OnHit(Behaviour<PhysicsBody> other)
	{
		Behaviour<Tag> t;
		if (DFS_SCENE->TryGetBehaviour<Tag>(other().Owner(), t))
		{
			if (t().tag == Tag::Asteroid)
			{
				health--;
				auto p = trans().LocalTranslationConst() - DFS_SCENE->GetBehaviour<Transform>(other().Owner())().LocalTranslationConst();
				body().AddImpulse({ p.x,p.y });
				hit = true;
			}
		}
	}

	void Shoot()
	{
	
		float2 mp = DFS_PLATFORM->DesktopToWorldCoords(DFS_INPUT->MousePos(), cam().view, cam().projection);
		auto [e, bvs] = DFS_SCENE->SpawnEntityLoad<Transform, PhysicsBody, Rendered, Tag>("Bullet");
		auto [t, b, r, tag] = bvs;
		tag().tag = Tag::Bullet;

		b().AddColider({
			.shape = Defenestrate::PhysCollider::CIRCLE,
			.dimensions = {
				.radius = 1.f,
			},
			.offset = {},
			.isTrigger = false
			});
		b().SetType(Defenestrate::PhysBody::BodyType::DYNAMIC);

		t().LocalTranslation() = trans().LocalTranslationConst() + glm::normalize(float3(mp,0.f));
		t().LocalScale() = float3(2.f, 2.f, 2.f);

		r().SetColour({ 1.f,1.f,1.f,1.f });
		r().SetTransform(t);


		b().AddForce(glm::normalize(mp) * shootForce);
	}

	// This function is called when the scene exits play
	virtual void OnExit() override
	{
		if (!body) return;
		body().onEnterCollision.Unsubscribe(std::bind(&Player::OnHit, this, std::placeholders::_1));
	}

private:
	int maxHealth = 15;
	int health = maxHealth;
	float shootForce = 150.f;
	float moveSpeed = 150.f;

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
		Defenestrate::SceneSerializer::Insert(&shootForce, sizeof(shootForce), data);
		Defenestrate::SceneSerializer::Insert(&moveSpeed, sizeof(moveSpeed), data);
		return data;
	}

	// This function is called when this behaviour is getting loaded from a scene file
	// DeSerialize your data here
	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		Defenestrate::SceneSerializer::ReadFrom(&maxHealth, sizeof(maxHealth), data);
		Defenestrate::SceneSerializer::ReadFrom(&health, sizeof(health), data);
		Defenestrate::SceneSerializer::ReadFrom(&shootForce, sizeof(shootForce), data);
		Defenestrate::SceneSerializer::ReadFrom(&moveSpeed, sizeof(moveSpeed), data);
	}

};