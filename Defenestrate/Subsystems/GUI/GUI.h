#pragma once
#include "Defenestrate/types.h"
#include "Defenestrate/common.h"
#include "Defenestrate/Platform/Platform.h"
#include "imgui.h"
#include <Defenestrate/Subsystems/GUI/ImGui_Extensions/imsearch.h>

namespace Defenestrate
{
	class GUI
	{
		friend class Core;
	public:
		~GUI();
		GUI();
	private:
		void Init(const EngineConfig& conf);
		void Shutdown();
		void SubscribeToEvents(std::shared_ptr<Platform> platform);
	private:
		void PollUI(const void* event);
		void BeginUI();
		void EndUI();

		void SetupTheme();
	private:
		struct Impl;
		std::unique_ptr<Impl> impl;
	};
}