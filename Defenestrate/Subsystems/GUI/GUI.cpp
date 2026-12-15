#include "GUI.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlgpu3.h"
#include <SDL3/SDL.h>
#include <filesystem>
#include <fstream>
#include <Defenestrate/Core/Core.h>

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

		// create default editor layout if it doesn't already exist
		if (!std::filesystem::exists("EditorLayout.ini"))
		{
			auto contents = Core::serviceLocator.Get<ResourceManager>()->GetVFS()->ReadFile("EditorLayout.ini");
			std::ofstream ini("EditorLayout.ini", std::ios::binary);
			if (!ini.is_open())
			{
				DFS_ERROR("Failed to create the default editor layout file.");
			}

			ini.write(reinterpret_cast<const char*>(contents.data()), contents.size());
			ini.close();
		}

		// create GUI window
		auto* displayMode = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());
		DFS_ASSERT_MSG(displayMode, SDL_GetError());

		float height = displayMode->h * conf.guiDesktopCoverPercent;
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
		ImSearch::CreateContext();

		ImGuiIO& io = ImGui::GetIO();
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
		io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
		io.IniFilename = "EditorLayout.ini";

		ImGui_ImplSDL3_InitForSDLGPU(impl->window);
		ImGui_ImplSDLGPU3_InitInfo init_info = {};
		init_info.Device = impl->device;
		init_info.ColorTargetFormat = SDL_GetGPUSwapchainTextureFormat(impl->device, impl->window);
		init_info.MSAASamples = SDL_GPU_SAMPLECOUNT_1;
		init_info.SwapchainComposition = SDL_GPU_SWAPCHAINCOMPOSITION_SDR;
		init_info.PresentMode = SDL_GPU_PRESENTMODE_VSYNC;
		ImGui_ImplSDLGPU3_Init(&init_info);

		SetupTheme();

		DFS_INFO("GUI Initialised succesfully!");
	}

	void GUI::Shutdown()
	{
		DFS_INFO("GUI shutting down...");
		SDL_WaitForGPUIdle(impl->device);
		ImGui_ImplSDL3_Shutdown();
		ImGui_ImplSDLGPU3_Shutdown();

		ImSearch::DestroyContext();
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

	//https://github.com/ocornut/imgui/issues/707#issuecomment-4107169777
	void GUI::SetupTheme()
	{
		ImGuiStyle& style = ImGui::GetStyle();
		ImVec4* colors = style.Colors;

		// --- 1. Sizing and Spacing (Industrial & Square) ---
		style.WindowPadding = ImVec2(10.0f, 10.0f);
		style.FramePadding = ImVec2(6.0f, 4.0f);
		style.ItemSpacing = ImVec2(8.0f, 4.0f);
		style.ScrollbarSize = 14.0f;
		style.GrabMinSize = 12.0f;

		// --- 2. Borders & Rounding (Gruvbox usually looks best with sharp or low rounding) ---
		style.WindowRounding = 2.0f;
		style.FrameRounding = 2.0f;
		style.PopupRounding = 2.0f;
		style.ScrollbarRounding = 2.0f;
		style.GrabRounding = 2.0f;
		style.TabRounding = 2.0f;

		style.WindowBorderSize = 1.0f;
		style.FrameBorderSize = 1.0f;
		style.PopupBorderSize = 1.0f;

		// --- 3. The Gruvbox Dark Hard Palette ---
		// Background: #1d2021 (Dark Hard) | Foreground: #ebdbb2
		// Red: #fb4934 | Green: #b8bb26 | Yellow: #fabd2f | Blue: #83a598
		// Gray: #928374 | Orange: #fe8019

		// Text
		colors[ImGuiCol_Text] = ImVec4(0.92f, 0.86f, 0.70f, 1.00f); // #ebdbb2
		colors[ImGuiCol_TextDisabled] = ImVec4(0.57f, 0.51f, 0.45f, 1.00f); // #928374

		// Backgrounds
		colors[ImGuiCol_WindowBg] = ImVec4(0.11f, 0.13f, 0.13f, 1.00f); // #1d2021
		colors[ImGuiCol_ChildBg] = ImVec4(0.11f, 0.13f, 0.13f, 0.00f);
		colors[ImGuiCol_PopupBg] = ImVec4(0.11f, 0.13f, 0.13f, 0.95f);

		// Borders
		colors[ImGuiCol_Border] = ImVec4(0.31f, 0.29f, 0.27f, 1.00f); // #504945
		colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

		// Frames
		colors[ImGuiCol_FrameBg] = ImVec4(0.24f, 0.22f, 0.21f, 1.00f); // #3c3836
		colors[ImGuiCol_FrameBgHovered] = ImVec4(0.31f, 0.29f, 0.27f, 1.00f); // #504945
		colors[ImGuiCol_FrameBgActive] = ImVec4(0.40f, 0.36f, 0.33f, 1.00f); // #665c54

		// Title Bars
		colors[ImGuiCol_TitleBg] = ImVec4(0.11f, 0.13f, 0.13f, 1.00f);
		colors[ImGuiCol_TitleBgActive] = ImVec4(0.11f, 0.13f, 0.13f, 1.00f);
		colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.11f, 0.13f, 0.13f, 1.00f);

		// Menus
		colors[ImGuiCol_MenuBarBg] = ImVec4(0.15f, 0.14f, 0.13f, 1.00f); // #282828

		// Scrollbars
		colors[ImGuiCol_ScrollbarBg] = ImVec4(0.11f, 0.13f, 0.13f, 1.00f);
		colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.31f, 0.29f, 0.27f, 1.00f);
		colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.40f, 0.36f, 0.33f, 1.00f);
		colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.57f, 0.51f, 0.45f, 1.00f);

		// Interactables
		colors[ImGuiCol_CheckMark] = ImVec4(0.72f, 0.73f, 0.15f, 1.00f); // #b8bb26 (Green)
		colors[ImGuiCol_SliderGrab] = ImVec4(0.51f, 0.65f, 0.60f, 1.00f); // #83a598 (Blue)
		colors[ImGuiCol_SliderGrabActive] = ImVec4(0.55f, 0.73f, 0.67f, 1.00f);
		colors[ImGuiCol_Button] = ImVec4(0.31f, 0.29f, 0.27f, 1.00f);
		colors[ImGuiCol_ButtonHovered] = ImVec4(0.98f, 0.29f, 0.20f, 1.00f); // #fb4934 (Red)
		colors[ImGuiCol_ButtonActive] = ImVec4(0.80f, 0.20f, 0.15f, 1.00f);
		colors[ImGuiCol_Header] = ImVec4(0.24f, 0.22f, 0.21f, 1.00f);
		colors[ImGuiCol_HeaderHovered] = ImVec4(0.31f, 0.29f, 0.27f, 1.00f);
		colors[ImGuiCol_HeaderActive] = ImVec4(0.40f, 0.36f, 0.33f, 1.00f);

		// Tabs
		colors[ImGuiCol_Tab] = ImVec4(0.24f, 0.22f, 0.21f, 1.00f);
		colors[ImGuiCol_TabHovered] = ImVec4(0.31f, 0.29f, 0.27f, 1.00f);
		colors[ImGuiCol_TabSelected] = ImVec4(0.31f, 0.29f, 0.27f, 1.00f);

		// Misc
		colors[ImGuiCol_PlotLines] = ImVec4(0.98f, 0.74f, 0.18f, 1.00f); // #fabd2f (Yellow)
		colors[ImGuiCol_TextSelectedBg] = ImVec4(0.31f, 0.29f, 0.27f, 1.00f);
		colors[ImGuiCol_NavHighlight] = ImVec4(0.98f, 0.29f, 0.20f, 1.00f);

#ifdef IMGUI_HAS_DOCK
		colors[ImGuiCol_DockingPreview] = ImVec4(0.72f, 0.73f, 0.15f, 0.50f);
		colors[ImGuiCol_DockingEmptyBg] = ImVec4(0.11f, 0.13f, 0.13f, 1.00f);
#endif
	}


	bool GUI::TextSearch(const char* label, const std::string& defaultText, std::string* entries, const size_t numEntries, std::function<void(const char*)> searchFoundCallback)
	{
		bool selected = false;
		static std::string selectedText = defaultText;

		// label
		ImGui::Text(label); ImGui::SameLine();

		// begin search
		if (ImGui::BeginCombo((std::string("##textSearch") + label).c_str(), selectedText.c_str()) && ImSearch::BeginSearch())
		{
			ImSearch::SearchBar();

			for (size_t i = 0; i < numEntries; i++)
			{
				ImSearch::SearchableItem(entries[i].c_str(), [&](const char* n) {
					if (ImGui::Selectable(n, n == selectedText))
					{
						selectedText = n;
						selected = true;
						searchFoundCallback(n);
					}
					});
			}
			ImSearch::EndSearch();
			ImGui::EndCombo();
		}
		else
		{
			selectedText = defaultText;
		}

		return selected;
	}
}