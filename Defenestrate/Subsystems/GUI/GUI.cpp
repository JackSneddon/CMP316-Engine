#include "GUI.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlgpu3.h"
#include <SDL3/SDL.h>

namespace Defenestrate
{
	struct GUI::Impl
	{
		SDL_Window* window;
		SDL_GPUDevice* device = nullptr;
	};

	GUI::~GUI()
	{
		
	}

	GUI::GUI() = default;

	void GUI::Init(const EngineConfig& conf)
	{
		DFS_INFO("Initialising GUI...");
		impl = std::make_unique<Impl>();

		// create GUI window
		float height = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay())->h * conf.guiDesktopCoverPercent;
		if (conf.showGUIWindow)
		{
			uint2 desktopSize = { height / conf.guiWindowAspect, height * conf.guiWindowAspect };
			impl->window = SDL_CreateWindow("GUI", desktopSize.x, desktopSize.y, 0);
		}
		else {
			impl->window = SDL_CreateWindow("GUI", 1, 1, 0);
			SDL_SetWindowPosition(impl->window, 0, 0);
		}
		if(!impl->window)DFS_FATAL("Failed to create GUI window, check your engine config. SDL Error: %s", SDL_GetError());

		// create GPU device
		impl->device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL | SDL_GPU_SHADERFORMAT_METALLIB, true, nullptr);
		if (!impl->device) DFS_FATAL("Failed to create GPU device. SDL Error: %s", SDL_GetError());

		if (!SDL_ClaimWindowForGPUDevice(impl->device, impl->window)) DFS_FATAL("Failed to claim GUI window for GPU device. SDL Error: %s", SDL_GetError());
		SDL_SetGPUSwapchainParameters(impl->device, impl->window, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, SDL_GPU_PRESENTMODE_VSYNC);

		SDL_ShowWindow(impl->window);

		// create imgui
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
		io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

		ImGui_ImplSDL3_InitForSDLGPU(impl->window);
		ImGui_ImplSDLGPU3_InitInfo init_info = {};
		init_info.Device = impl->device;
		init_info.ColorTargetFormat = SDL_GetGPUSwapchainTextureFormat(impl->device, impl->window);
		init_info.MSAASamples = SDL_GPU_SAMPLECOUNT_1;
		init_info.SwapchainComposition = SDL_GPU_SWAPCHAINCOMPOSITION_SDR;
		init_info.PresentMode = SDL_GPU_PRESENTMODE_VSYNC;
		ImGui_ImplSDLGPU3_Init(&init_info);

		DFS_INFO("GUI Initialised succesfully!");
	}

	void GUI::Shutdown()
	{
		DFS_INFO("GUI shutting down...");
		SDL_WaitForGPUIdle(impl->device);
		ImGui_ImplSDL3_Shutdown();
		ImGui_ImplSDLGPU3_Shutdown();
		ImGui::DestroyContext();

		SDL_ReleaseWindowFromGPUDevice(impl->device, impl->window);
		SDL_DestroyGPUDevice(impl->device);
		SDL_DestroyWindow(impl->window);
		DFS_INFO("Success!");
	}

	void GUI::SubscribeToEvents(std::shared_ptr<Platform> platform)
	{
		platform->SubscribeToSytemEvents(std::bind(&GUI::PollUI, this, std::placeholders::_1));
	}

	void GUI::PollUI(const void* event)
	{
		ImGui_ImplSDL3_ProcessEvent((const SDL_Event*)event);
	}

	void GUI::BeginUI()
	{
		ImGui_ImplSDLGPU3_NewFrame();
		ImGui_ImplSDL3_NewFrame();
		ImGui::NewFrame();
	}

	void GUI::EndUI()
	{
		ImGui::Render();
		ImDrawData* drawData = ImGui::GetDrawData();
		const bool minimised = (drawData->DisplaySize.x <= 0.0f || drawData->DisplaySize.y <= 0.0f);

		SDL_GPUCommandBuffer* cmd = SDL_AcquireGPUCommandBuffer(impl->device);

		SDL_GPUTexture* swapchain_texture = nullptr;
		SDL_WaitAndAcquireGPUSwapchainTexture(cmd, impl->window, &swapchain_texture, nullptr, nullptr);

		if (swapchain_texture != nullptr && !minimised)
		{
			ImGui_ImplSDLGPU3_PrepareDrawData(drawData, cmd);

			SDL_GPUColorTargetInfo target_info = {};
			target_info.texture = swapchain_texture;
			target_info.clear_color = SDL_FColor{ 0.0f, 0.0f, 0.0f, 1.0f };
			target_info.load_op = SDL_GPU_LOADOP_CLEAR;
			target_info.store_op = SDL_GPU_STOREOP_STORE;
			target_info.mip_level = 0;
			target_info.layer_or_depth_plane = 0;
			target_info.cycle = false;

			SDL_GPURenderPass* pass = SDL_BeginGPURenderPass(cmd, &target_info, 1, nullptr);
			ImGui_ImplSDLGPU3_RenderDrawData(drawData, cmd, pass);
			SDL_EndGPURenderPass(pass);
		}

		// secondary viewport windows
		if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
		{
			ImGui::UpdatePlatformWindows();
			ImGui::RenderPlatformWindowsDefault();
		}

		SDL_SubmitGPUCommandBuffer(cmd);
	}
}