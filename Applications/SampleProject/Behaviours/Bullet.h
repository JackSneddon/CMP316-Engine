#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>
#include "Tag.h"
#include "Rendered.h"
#include "Player.h"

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


	}

	virtual void OnStart() override
	{
		body().AddColider({
			.shape = Defenestrate::PhysCollider::CIRCLE,
			.dimensions = {
				.radius = 1.f,
			},
			.offset = {},
			.isTrigger = false
			});
		body().SetType(Defenestrate::PhysBody::BodyType::DYNAMIC);
		body().SetLinearDamping(2.5f);

		win().SetWindowSize({ 25,25 });
		win().MovedByTransform();


		// visual bullet child
		auto [ce, cbvs] = DFS_SCENE->SpawnEntityLoad<Transform, Rendered>(DFS_SCENE->GetName(entity) + "_VIS");
		auto [tc, r] = cbvs;

		child = ce;
		spriteTrans = tc;
		sprite = r;


		spriteTrans().SetParent(trans);
		spriteTrans().LocalTranslation() = { 0.5f, -0.5f, 1.f };
		spriteTrans().LocalScale() = { 0.5f,0.5f,1.f };


		sprite().SetColour({ 1.f,1.f,1.f,1.f });
		sprite().SetTransform(spriteTrans);
		sprite().SetTexture(DFS_RESOURCE_MAN->Load<Defenestrate::Texture>("bullet", "Textures/Bullet.png"));

		body().onEnterCollision.Subscribe(std::bind(&Bullet::OnHit, this, std::placeholders::_1));
		DFS_INPUT->SubscribeToKeypress(Defenestrate::Key::SPACE, std::bind(&Bullet::Shoot, this));

		for (auto [h, b] : DFS_SCENE->GetBucket<Camera>())
		{
			cam = h;
			break;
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

		//prevV = body().GetVelocity();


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

	void Shoot()
	{
		float3 target = glm::normalize(float3(DFS_PLATFORM->DesktopToWorldCoords(DFS_INPUT->MousePos(), cam().view, cam().projection), 0.f) - trans().LocalTranslationConst());
		body().AddForce(float2(target.x, target.y) * 8000.f);
	}

	void OnHit(Behaviour<PhysicsBody> other)
	{
		Behaviour<Tag> t;
		if (DFS_SCENE->TryGetBehaviour<Tag>(other().Owner(), t))
		{
			if (t().tag == Tag::Asteroid)
			{
				score++;
			}
		}
	}

	virtual void OnDrawUI() override
	{
		ImGui::SetNextWindowSize(ImVec2(360, 360), ImGuiCond_FirstUseEver);

		ImGui::PushStyleColor(ImGuiCol_WindowBg,ImVec4(0.025f, 0.02f, 0.09f, 1.0f));

		ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(0.0f, 0.9f, 1.0f, 1.0f));

		ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 2.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 4.0f);

		ImGui::Begin("SCORE");

		ImDrawList* draw = ImGui::GetWindowDrawList();

		ImVec2 pos = ImGui::GetWindowPos();
		ImVec2 size = ImGui::GetWindowSize();

		
		ImGui::SetCursorPosY(20);

		ImGui::SetWindowFontScale(1.2f);
		ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(1.0f, 0.1f, 0.7f, 1.0f));

		ImGui::SetCursorPosX(85);
		ImGui::Text("ASTEROIDS HIT");

		ImGui::PopStyleColor();
		ImGui::SetWindowFontScale(1.0f);

		ImGui::Spacing();

		draw->AddLine(
			ImVec2(pos.x + 20, pos.y + 75),
			ImVec2(pos.x + size.x - 20, pos.y + 75),
			IM_COL32(0, 230, 255, 255), 2.0f
		);

		char buffer[32];
		snprintf(buffer, sizeof(buffer), "%08d", score);

		ImVec2 textSize = ImGui::CalcTextSize(buffer);
		float scale = 2.0f;

		ImGui::SetCursorPosY(95);
		ImGui::SetCursorPosX((size.x - textSize.x * scale) * 0.5f);

		ImGui::SetWindowFontScale(scale);

		ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(0.0f, 0.95f, 1.0f, 1.0f));

		ImGui::Text("%s", buffer);

		ImGui::PopStyleColor();
		ImGui::SetWindowFontScale(1.0f);

		ImGui::SetCursorPosY(160);
		ImGui::SetCursorPosX(110);

		ImGui::PushStyleColor(ImGuiCol_Text,ImVec4(1.0f, 0.2f, 0.65f, 1.0f));

		ImGui::Text("HEALTH: %i / %i", Player::health, Player::maxHealth);
		ImGui::Spacing();
		ImGui::Text("CONTROLS:");
		ImGui::Text("SPACE: shoot bullet to cursor");
		ImGui::Text("WASD: move (you are the wasp)");
		ImGui::Text("Shoot asteroids for points, avoid being hit by them.");

		ImGui::PopStyleColor();


		ImGui::End();

		ImGui::PopStyleVar(2);
		ImGui::PopStyleColor(2);
	}


	// This function is called when the scene exits play
	virtual void OnExit() override
	{
		body().onEnterCollision.Unsubscribe(std::bind(&Bullet::OnHit, this, std::placeholders::_1));
		DFS_INPUT->UnSubscribeFromKeypress(Defenestrate::Key::SPACE, std::bind(&Bullet::Shoot, this));

	}

public:

	int score = 0;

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