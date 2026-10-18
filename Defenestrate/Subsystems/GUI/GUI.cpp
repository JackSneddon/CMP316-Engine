#include "GUI.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"
#include <SDL3/SDL.h>

namespace Defenestrate
{
	struct GUI::Impl
	{
		SDL_Window* window;
		SDL_Renderer* renderer;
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
		uint2 desktopSize = {height / conf.guiWindowAspect, height * conf.guiWindowAspect};
		impl->window = SDL_CreateWindow("GUI", desktopSize.x, desktopSize.y, 0);
		if(!impl->window)DFS_FATAL("Failed to create GUI window, check your engine config. SDL Error: %s", SDL_GetError());

		// create renderer for GUI
		impl->renderer = SDL_CreateRenderer(impl->window, nullptr);
		SDL_SetRenderVSync(impl->renderer, 1);
		if(!impl->renderer)DFS_FATAL("Failed to create GUI renderer. SDL Error: %s", SDL_GetError());

		SDL_ShowWindow(impl->window);

		// create imgui
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
		io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

		ImGui_ImplSDL3_InitForSDLRenderer(impl->window, impl->renderer);
		ImGui_ImplSDLRenderer3_Init(impl->renderer);

		DFS_INFO("GUI Initialised succesfully!");
	}

	void GUI::Shutdown()
	{
		DFS_INFO("Shutting down GUI...");
		ImGui_ImplSDLRenderer3_Shutdown();
		ImGui_ImplSDL3_Shutdown();
		ImGui::DestroyContext();

		SDL_DestroyRenderer(impl->renderer);
		SDL_DestroyWindow(impl->window);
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
		ImGui_ImplSDLRenderer3_NewFrame();
		ImGui_ImplSDL3_NewFrame();
		ImGui::NewFrame();
	}

	void GUI::EndUI()
	{
		ImGui::Render();
		SDL_SetRenderDrawColor(impl->renderer, 0, 0, 0, 255);
		SDL_RenderClear(impl->renderer);
		ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), impl->renderer);

		ImGui::UpdatePlatformWindows();
		ImGui::RenderPlatformWindowsDefault();

		SDL_RenderPresent(impl->renderer);
	}
}