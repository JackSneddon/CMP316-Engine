#pragma once
#include "Transform.h"
#include "Camera.h"
#include <Defenestrate/Defenestrate.h>

class WindowRep : public Defenestrate::BehaviorBase
{
public:
	WindowRep() = default;
	WindowRep(const uint2 winSize) : windowSize(winSize) {};
	~WindowRep()
	{
		OnExit();
	}
	DEFAULT_COPY_MOVE(WindowRep)

public: // scene funcs
	void OnLoad() override
	{
		platform = Defenestrate::Core::serviceLocator.Get<Defenestrate::Platform>();
		

		if(!transform) transform = DFS_SCENE->RequireJust<Transform>(entity);
		
		// also moves the window
		MakeWindow();
	}

	void OnWindowMoved() override
	{
		if (moveWindowOrByWindow || !cam) return;

		auto coords = platform->DesktopToWorldCoords(platform->GetWindowPos(window), cam().view, cam().projection);
		transform().LocalTranslation() = float3(coords.x, coords.y, 1.f);
		
	}

	void OnRender() override
	{
		if (!moveWindowOrByWindow || !cam) return;

		auto coords = platform->WorldToDesktopCoords(transform().Translation(), cam().view, cam().projection);
		platform->MoveWindowTo(window, coords);
	}

	void OnExit() override
	{
		if (!swap) return;
		platform->DeleteWindow(window);
		swap.reset();
	}


	void OnDrawEditor() override
	{
		ImGui::Checkbox("Move window or by window", &moveWindowOrByWindow);

		int2 ws = windowSize;
		if (ImGui::InputInt2("Window Size", (int*)&ws)) { windowSize = ws; }

		if (ImGui::Button("Remake window"))
		{
			MakeWindow();
		}
	}

public:
	void SetWindowSize(const uint2& winSize) 
	{ 
		windowSize = winSize; 
		if (swap) MakeWindow();
	}

	void MakeWindow()
	{
		platform = DFS_PLATFORM;
		if (swap) // remaking window
		{
			platform->DeleteWindow(window);
			swap.reset();
		}

		for (auto& [h, b] : DFS_SCENE->GetBucket<Camera>())
		{
			cam = h;
			break;
		}

		uint2 monitorDim = platform->GetDesktopSize();

		static const char* windowNames[] = {
			"Linux",
			"Frame",
			"Hi I am a window",
			"I am not a window, you are!",
			"Hi :)",
			"Window Name Here",
			"Bug",
			"Defenestrate",
			"I am rectangular",
			"Move me!",
			"Don't close me! please!",
			"The uhm oh wait. Genius will come to me. You should name it 'ErrOorEeerOOOoor'. Like window noises when they get cleaned"
		};

		Defenestrate::WindowDesc winDesc = {};
		winDesc.dimensions = windowSize;
		winDesc.title = windowNames[rand() % _countof(windowNames)];
		window = platform->MakeWindow(winDesc);

		Defenestrate::SwapChainDesc desc = {};
		desc.bufferCount = 3;
		desc.dimensions = winDesc.dimensions;
		desc.windowHandle = window;
		desc.rawWindowHandle = platform->GetWindowRawHandle(desc.windowHandle);

		swap = Defenestrate::SwapChain::CreateSwapChain(desc);
		swap->SetScissor(winDesc.dimensions, winDesc.dimensions);

		Defenestrate::FrameBufferSpec fbSpec = {};
		fbSpec.swapchainTarget = true;
		fbSpec.dimensions = winDesc.dimensions;
		fbSpec.sampleCount = 3;

		auto fb = Defenestrate::FrameBuffer::CreateBuffer(fbSpec);
		fb->CreateRenderTargets(swap.get());
		swap->SetFrameBuffer(fb);

		if (cam)
		{
			auto coords = platform->WorldToDesktopCoords(transform().Translation(), cam().view, cam().projection);
			platform->MoveWindowTo(window, coords);
		}
	}

	void SetTransform(Behaviour<Transform> t) { transform = t; }
	Behaviour<Transform> GetTransform() { return transform; }
	Defenestrate::SwapChainRef GetSwap() { return swap; }

	void MovedByTransform() { moveWindowOrByWindow = true; }
	void MovedByWindow() { moveWindowOrByWindow = false; }
	bool IsMovedByWindow() { return !moveWindowOrByWindow; }
private:
	bool moveWindowOrByWindow = false;
	uint2 windowSize;
	Behaviour<Transform> transform;
	Behaviour<Camera> cam;

	Defenestrate::WindowHandle window;
	Defenestrate::SwapChainRef swap;

	std::shared_ptr<Defenestrate::Platform> platform;

public: // serialiation
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		Defenestrate::SceneSerializer::Insert(&windowSize, sizeof(windowSize), data);
		Defenestrate::SceneSerializer::Insert(&moveWindowOrByWindow, sizeof(moveWindowOrByWindow), data);

		return data;
	}

	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		Defenestrate::SceneSerializer::ReadFrom(&windowSize, sizeof(windowSize), data);
		Defenestrate::SceneSerializer::ReadFrom(&moveWindowOrByWindow, sizeof(moveWindowOrByWindow), data);
	}

};