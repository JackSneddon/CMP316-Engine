#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>
#include "Tag.h"
#include "Rendered.h"
#include <Defenestrate/Application/App.h>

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
		body().SetUpdateRotation(false);
	}

	// This function is called when play starts
	virtual void OnStart() override
	{
		body().onEnterCollision.Subscribe(std::bind(&Player::OnHit, this, std::placeholders::_1));    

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
		win().MovedByTransform();

		spriteTrans().LocalScale() = { 3.f,3.f,1.f };
		spriteTrans().LocalTranslation() = { 1.f, -1.f, 0.f };
	}

	// This function is called every frame, where dt is the time since the last frame
	virtual void OnTick(const float& dt)
	{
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
		if (health <= 0) return;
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
		if (hit || health<= 0)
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
		if (health <= 0)
		{
			ImGui::SetNextWindowSize(ImVec2(360, 200), ImGuiCond_FirstUseEver);

			ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.f,0.f,0.f,1.f));
			ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 0.f, 0.0f, 1.0f));
			ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 2.0f);
			ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 4.0f);

			ImGui::Begin("GAME OVER");

			ImGui::SetWindowFontScale(3.f);
			ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.1f, 0.7f, 1.0f));

			ImGui::Text("YOU DIED");

			ImGui::PopStyleColor();
			ImGui::SetWindowFontScale(1.0f);

			if (ImGui::Button("Close Game"))
			{
				Defenestrate::App::StopApp();
			}

			ImGui::End();

			ImGui::PopStyleVar(2);
			ImGui::PopStyleColor(2);
		}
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
				auto p = glm::normalize(trans().LocalTranslationConst() - DFS_SCENE->GetBehaviour<Transform>(other().Owner())().LocalTranslationConst()) * 150.f;
				body().AddImpulse({ p.x,p.y });
				hit = true;
			}
		}
	}

	// This function is called when the scene exits play
	virtual void OnExit() override
	{
		if (!body) return;
		body().onEnterCollision.Unsubscribe(std::bind(&Player::OnHit, this, std::placeholders::_1));
	}

public:
	inline static int maxHealth = 15;
	inline static int health = maxHealth;
private:
	float shootForce = 150.f;
	float moveSpeed = 150.f;

	float survived = 0.f;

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