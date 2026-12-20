#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>
#include "Rendered.h"
#include <stack>

namespace DFS = Defenestrate;

class IntroSplasher : public DFS::BehaviorBase
{
public:
	IntroSplasher() = default;
	virtual ~IntroSplasher() = default;
	DEFAULT_COPY_MOVE(IntroSplasher);

public:
	// This function is called when the scene loads or this behaviour is added to an entity
	virtual void OnLoad() override
	{
		timer = 0.5f;
		tex = DFS_RESOURCE_MAN->Load<DFS::Texture>("title", "Textures/title.png");
		texSolid = DFS_RESOURCE_MAN->Load<DFS::Texture>("solid", "Textures/solid.png");

		for (auto [h, b] : DFS_SCENE->GetBucket<Camera>())
		{
			cam = h;
		}

		const auto dim = DFS_PLATFORM->GetDesktopSize();
		const auto winSize = int2(dim.x * 0.25f, dim.y * 0.18f);

		positions.push(DFS_PLATFORM->DesktopToWorldCoords(  // bottom left - 4
			{
				dim.y * 0.05f,
				dim.y - ((dim.y * 0.05f) + winSize.y)
			},
			cam().view,
			cam().projection
		));

		positions.push(DFS_PLATFORM->DesktopToWorldCoords(  // top right - 3
			{
				dim.x - ((dim.y * 0.05f) + winSize.x),
				dim.y * 0.05f
			},
			cam().view,
			cam().projection
		));

		positions.push(DFS_PLATFORM->DesktopToWorldCoords(  // bottom right - 2
			{
				dim.x - ((dim.y * 0.05f) + winSize.x),
				dim.y - ((dim.y * 0.05f) + winSize.y)
			},
			cam().view,
			cam().projection
		));

		positions.push(DFS_PLATFORM->DesktopToWorldCoords(  // top left - 1
			{
				dim.y * 0.05f,
				dim.y * 0.05f,
			},
			cam().view,
			cam().projection
			));

		srand(time(0));
		for (int i = 0; i < 15; i++)
		{
			positions.push(DFS_PLATFORM->DesktopToWorldCoords(  // top left - 1
				{
					rand() % dim.x,
					rand() % dim.y,
				},
				cam().view,
				cam().projection
				));
		}
	}

	// This function is called when play starts
	virtual void OnStart() override
	{
		const auto dim = DFS_PLATFORM->GetDesktopSize();
		const auto winSize = int2(dim.x * 0.25f, dim.y * 0.18f);

		auto [e, b] = DFS_SCENE->SpawnEntityLoad<WindowRep, Rendered>("AnimWin");
		auto [w, r] = b;
		win = w;
		flash = r;
		trans = win().GetTransform();

		win().MovedByTransform();
		win().SetWindowSize(winSize);
		auto p = positions.top(); positions.pop();
		trans().LocalTranslation() = { p.x,p.y,0.f };
		trans().LocalScale() = { 100.f,100.f,1.f };

		win().MakeWindow();

		flash().SetColour({ 1.f,1.f,1.f,1.f });
		flash().SetTexture(texSolid);

		timer = 0.1f;
	}

	// This function is called every frame, where dt is the time since the last frame
	virtual void OnTick(const float& dt)
	{
		if (timer <= 0.f && !positions.empty())
		{
			auto p = positions.top(); positions.pop();
			trans().LocalTranslation() = { p.x,p.y,0.f };
			timer = timet;
			timet *= 0.85f;
		}

		if (positions.empty() && !finalMove)
		{
			finalMove = true;

			const auto dim = DFS_PLATFORM->GetDesktopSize();
			const auto winSize = int2(dim.x * 0.65f, dim.y * 0.65f);

			win().SetWindowSize(winSize);
			auto p = DFS_PLATFORM->DesktopToWorldCoords(
				{
					(dim.x - winSize.x)*0.5f,
					(dim.y - winSize.y)*0.5f,
				},
				cam().view,
				cam().projection
				);

			trans().LocalTranslation() = { p.x,p.y, 1.f };
			flash().SetColour({ 0.f,0.f,0.f,0.f });

			// spawn graphic
			auto [e, b] = DFS_SCENE->SpawnEntityLoad<Transform, Rendered>("Graphic");
			auto [t, r] = b;

			r().SetColour({ 1.f,1.f,1.f,1.f });
			r().SetTransparent(true);
			r().SetTexture(tex);

			t().LocalScale() = { dim.y * 0.05f, dim.y * 0.04f, 1.f };
		}

		timer -= dt;

		if (DFS_INPUT->IsPressed(DFS::Key::SPACE))
		{
			DFS_SCENE_MAN->LoadScene("Scenes/main.scene");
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

	}

private:
	float timer = 0.5f;
	float timet = 0.5f;
	std::stack<float2> positions;
	DFS::ResourceHandle tex;
	DFS::ResourceHandle texSolid;

	Behaviour<Camera> cam;

	bool finalMove = false;
	Behaviour<WindowRep> win;
	Behaviour<Transform> trans;
	Behaviour<Rendered> flash;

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