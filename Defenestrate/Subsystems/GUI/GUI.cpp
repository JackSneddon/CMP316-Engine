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
		// Classic Steam style by metasprite from ImThemes
		ImGuiStyle& style = ImGui::GetStyle();

		style.Alpha = 1.0f;
		style.DisabledAlpha = 0.6f;
		style.WindowPadding = ImVec2(8.0f, 8.0f);
		style.WindowRounding = 0.0f;
		style.WindowBorderSize = 1.0f;
		style.WindowMinSize = ImVec2(32.0f, 32.0f);
		style.WindowTitleAlign = ImVec2(0.0f, 0.5f);
		style.WindowMenuButtonPosition = ImGuiDir_Left;
		style.ChildRounding = 0.0f;
		style.ChildBorderSize = 1.0f;
		style.PopupRounding = 0.0f;
		style.PopupBorderSize = 1.0f;
		style.FramePadding = ImVec2(4.0f, 3.0f);
		style.FrameRounding = 0.0f;
		style.FrameBorderSize = 1.0f;
		style.ItemSpacing = ImVec2(8.0f, 4.0f);
		style.ItemInnerSpacing = ImVec2(4.0f, 4.0f);
		style.CellPadding = ImVec2(4.0f, 2.0f);
		style.IndentSpacing = 21.0f;
		style.ColumnsMinSpacing = 6.0f;
		style.ScrollbarSize = 14.0f;
		style.ScrollbarRounding = 0.0f;
		style.GrabMinSize = 10.0f;
		style.GrabRounding = 0.0f;
		style.TabRounding = 0.0f;
		style.TabBorderSize = 0.0f;
		style.TabCloseButtonMinWidthSelected = 0.0f;
		style.TabCloseButtonMinWidthUnselected = 0.0f;
		style.ColorButtonPosition = ImGuiDir_Right;
		style.ButtonTextAlign = ImVec2(0.5f, 0.5f);
		style.SelectableTextAlign = ImVec2(0.0f, 0.0f);

		style.Colors[ImGuiCol_Text] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
		style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.49803922f, 0.49803922f, 0.49803922f, 1.0f);
		style.Colors[ImGuiCol_WindowBg] = ImVec4(0.28627452f, 0.3372549f, 0.25882354f, 1.0f);
		style.Colors[ImGuiCol_ChildBg] = ImVec4(0.28627452f, 0.3372549f, 0.25882354f, 1.0f);
		style.Colors[ImGuiCol_PopupBg] = ImVec4(0.23921569f, 0.26666668f, 0.2f, 1.0f);
		style.Colors[ImGuiCol_Border] = ImVec4(0.5372549f, 0.5686275f, 0.50980395f, 0.5f);
		style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.13725491f, 0.15686275f, 0.10980392f, 0.52f);
		style.Colors[ImGuiCol_FrameBg] = ImVec4(0.23921569f, 0.26666668f, 0.2f, 1.0f);
		style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.26666668f, 0.29803923f, 0.22745098f, 1.0f);
		style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.29803923f, 0.3372549f, 0.25882354f, 1.0f);
		style.Colors[ImGuiCol_TitleBg] = ImVec4(0.23921569f, 0.26666668f, 0.2f, 1.0f);
		style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.28627452f, 0.3372549f, 0.25882354f, 1.0f);
		style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.0f, 0.0f, 0.0f, 0.51f);
		style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.23921569f, 0.26666668f, 0.2f, 1.0f);
		style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.34901962f, 0.41960785f, 0.30980393f, 1.0f);
		style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.2784314f, 0.31764707f, 0.23921569f, 1.0f);
		style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.24705882f, 0.29803923f, 0.21960784f, 1.0f);
		style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.22745098f, 0.26666668f, 0.20784314f, 1.0f);
		style.Colors[ImGuiCol_CheckMark] = ImVec4(0.5882353f, 0.5372549f, 0.1764706f, 1.0f);
		style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.34901962f, 0.41960785f, 0.30980393f, 1.0f);
		style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.5372549f, 0.5686275f, 0.50980395f, 0.5f);
		style.Colors[ImGuiCol_Button] = ImVec4(0.28627452f, 0.3372549f, 0.25882354f, 0.4f);
		style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.34901962f, 0.41960785f, 0.30980393f, 1.0f);
		style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.5372549f, 0.5686275f, 0.50980395f, 0.5f);
		style.Colors[ImGuiCol_Header] = ImVec4(0.34901962f, 0.41960785f, 0.30980393f, 1.0f);
		style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.34901962f, 0.41960785f, 0.30980393f, 0.6f);
		style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.5372549f, 0.5686275f, 0.50980395f, 0.5f);
		style.Colors[ImGuiCol_Separator] = ImVec4(0.13725491f, 0.15686275f, 0.10980392f, 1.0f);
		style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.5372549f, 0.5686275f, 0.50980395f, 1.0f);
		style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.5882353f, 0.5372549f, 0.1764706f, 1.0f);
		style.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.1882353f, 0.22745098f, 0.1764706f, 0.0f);
		style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.5372549f, 0.5686275f, 0.50980395f, 1.0f);
		style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.5882353f, 0.5372549f, 0.1764706f, 1.0f);
		style.Colors[ImGuiCol_Tab] = ImVec4(0.34901962f, 0.41960785f, 0.30980393f, 1.0f);
		style.Colors[ImGuiCol_TabHovered] = ImVec4(0.5372549f, 0.5686275f, 0.50980395f, 0.78f);
		style.Colors[ImGuiCol_TabSelected] = ImVec4(0.5882353f, 0.5372549f, 0.1764706f, 1.0f);
		style.Colors[ImGuiCol_TabDimmed] = ImVec4(0.23921569f, 0.26666668f, 0.2f, 1.0f);
		style.Colors[ImGuiCol_TabDimmedSelected] = ImVec4(0.34901962f, 0.41960785f, 0.30980393f, 1.0f);
		style.Colors[ImGuiCol_PlotLines] = ImVec4(0.60784316f, 0.60784316f, 0.60784316f, 1.0f);
		style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.5882353f, 0.5372549f, 0.1764706f, 1.0f);
		style.Colors[ImGuiCol_PlotHistogram] = ImVec4(1.0f, 0.7764706f, 0.2784314f, 1.0f);
		style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.0f, 0.6f, 0.0f, 1.0f);
		style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.1882353f, 0.1882353f, 0.2f, 1.0f);
		style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(0.30980393f, 0.30980393f, 0.34901962f, 1.0f);
		style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.22745098f, 0.22745098f, 0.24705882f, 1.0f);
		style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
		style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.0f, 1.0f, 1.0f, 0.06f);
		style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.5882353f, 0.5372549f, 0.1764706f, 1.0f);
		style.Colors[ImGuiCol_DragDropTarget] = ImVec4(0.7294118f, 0.6666667f, 0.23921569f, 1.0f);
		style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.5882353f, 0.5372549f, 0.1764706f, 1.0f);
		style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.0f, 1.0f, 1.0f, 0.7f);
		style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.8f, 0.8f, 0.8f, 0.2f);
		style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.8f, 0.8f, 0.8f, 0.35f);

#ifdef IMGUI_HAS_DOCK
		style.Colors[ImGuiCol_DockingPreview] = ImVec4(0.72f, 0.73f, 0.15f, 0.50f);
		style.Colors[ImGuiCol_DockingEmptyBg] = ImVec4(0.11f, 0.13f, 0.13f, 1.00f);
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