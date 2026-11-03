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
				inspectorGroups[b->entity.id].push_back(std::make_pair(typeindex, b));
				};

			bucket->ForEach(collector);
		}

		for (auto& [entityID, behaviours] : inspectorGroups)
		{

			ImGui::PushID(entityID);

			if (ImGui::TreeNodeEx("Entity", ImGuiTreeNodeFlags_DefaultOpen, "Entity: %i", entityID))
			{
				for (auto& [type, b] : behaviours)
				{
					ImGui::PushID(b);
					if (ImGui::CollapsingHeader(type.name()))
					{
						b->OnDrawEditor();
					}

					ImGui::PopID();
				}

				ImGui::TreePop();
			}

			ImGui::PopID();
		}
	}
}