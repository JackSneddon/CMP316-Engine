#include "Editor.h"
#include <Defenestrate/Subsystems/GUI/GUI.h>

namespace Defenestrate
{
	void Editor::DrawEditorUI()
	{
		inspectorGroups.clear();
		auto* scene = BehaviorBase::scene;

		for (auto& [typeindex, bucket] : scene->tub)
		{
			std::function<void(BehaviorBase*)> collector = [this, typeindex](BehaviorBase* b) {
				inspectorGroups[b->entity].push_back(std::make_pair(typeindex, b));
				};

			bucket->ForEach(collector);
		}

		for (auto& [entity, behaviours] : inspectorGroups)
		{

			ImGui::PushID(entity.id);

			if (ImGui::TreeNodeEx("Entity", ImGuiTreeNodeFlags_DrawLinesFull | ImGuiTreeNodeFlags_Framed, "Entity: %i", entity.id))
			{
				// listing and modifying behaviours
				for (auto& [type, b] : behaviours)
				{
					ImGui::PushID(b);
					if (ImGui::TreeNodeEx(type.name(), ImGuiTreeNodeFlags_DrawLinesFull))
					{
						b->OnDrawEditor();
						ImGui::TreePop();
					}

					ImGui::PopID();
				}

				// adding behaviours
				static const char* selectedBehaviour = behaviourAdders.begin()->first.name();
				ImGui::SeparatorText("Add Behaviour");
				if (ImGui::BeginCombo("##AddBehaviours", selectedBehaviour))
				{
					if (ImSearch::BeginSearch())
					{
						ImSearch::SearchBar();

						for (auto& [type, adder] : behaviourAdders)
						{
							ImSearch::SearchableItem(type.name(), [adder, entity, scene](const char* name) {
								if (ImGui::Selectable(name, name == selectedBehaviour))
								{
									selectedBehaviour = name;
									adder(entity, scene);
								}
								});
						}

						ImSearch::EndSearch();
					}

					ImGui::EndCombo();
				}

				ImGui::TreePop();
			}
			ImGui::PopID();
		}
	}
}