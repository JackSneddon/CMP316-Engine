#pragma once
#include "Defenestrate/types.h"
#include "Defenestrate/common.h"
#include "Defenestrate/Platform/Platform.h"
#include <Defenestrate/Subsystems/EntityManagement/BehaviourBase.h>
#include <Defenestrate/Subsystems/EntityManagement/Scene.h>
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
	public:
		template<class T>
		static bool BehaviourSource(const char* label, std::string& selectedName, Behaviour<T>& fill)
		{
			auto* scene = BehaviorBase::scene;
			bool selected = false;

			Bucket<T>& bucket = scene->GetBucket<T>();
			std::vector<std::string> names;
			names.reserve(bucket.size());

			// get names of all entities with this behaviour
			for (auto& [h, b] : bucket)
			{
				names.push_back(scene->GetName({ h.owner }));
			}
			if (names.empty()) return false;

			// label
			ImGui::Text(label); ImGui::SameLine();

			// begin search
			if (ImGui::BeginCombo((std::string("##behaviourSearch") + label).c_str(), selectedName.c_str()) && ImSearch::BeginSearch())
			{
				ImSearch::SearchBar();

				for (auto& name : names)
				{
					ImSearch::SearchableItem(name.c_str(), [&](const char* n) {
						if (ImGui::Selectable(n, n == selectedName))
						{
							selectedName = n;
							selected = true;
						}
						});
				}
				ImSearch::EndSearch();
				ImGui::EndCombo();
			}

			if (selected)
			{
				fill = scene->GetBehaviour<T>(scene->GetEntityByName(selectedName));

				return true;
			}

			return false;
		}
		static bool TextSearch(const char* label, std::string& defaultText, std::string* entries, const size_t numEntries, std::function<void(const char*)> searchFoundCallback);
	private:
		struct Impl;
		std::unique_ptr<Impl> impl;
	};
}