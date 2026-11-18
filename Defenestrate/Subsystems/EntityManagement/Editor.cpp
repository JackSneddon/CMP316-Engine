#include "Editor.h"
#include <Defenestrate/Subsystems/GUI/GUI.h>
#include <Defenestrate/Core/Core.h>

namespace Defenestrate
{
	void Editor::DrawEditorUI()
	{
		inspectorGroups.clear();
		auto* scene = BehaviorBase::scene;

		// collect and group behaviours to entities
		for (auto& [typeindex, bucket] : scene->tub)
		{
			std::function<void(BehaviorBase*)> collector = [this, typeindex](BehaviorBase* b) {
				inspectorGroups[b->entity].push_back(std::make_pair(typeindex, b));
				};

			bucket->ForEach(collector);
		}


		// display all the behaviours under each entity
		for (auto& [entity, behaviours] : inspectorGroups)
		{

			ImGui::PushID(entity.id);

			if (ImGui::TreeNodeEx("Entity", ImGuiTreeNodeFlags_DrawLinesFull | ImGuiTreeNodeFlags_Framed, "Entity: %s", scene->GetName(entity).c_str()))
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

		// create new entity
		if (ImGui::CollapsingHeader("Create new Entity"))
		{
			// stage new behaviours to add
			static const char* selectedBehaviour = behaviourAdders.begin()->first.name();
			ImGui::SeparatorText("Stage Behaviours"); ImGui::SameLine();
			if (ImGui::BeginCombo("##AddBehaviours", selectedBehaviour))
			{
				if (ImSearch::BeginSearch())
				{
					ImSearch::SearchBar();

					for (auto& [type, adder] : behaviourAdders)
					{
						if (stagedAddedBehaviours.contains(type)) continue; // don't display already staged behaviours

						ImSearch::SearchableItem(type.name(), [&](const char* name) {
							if (ImGui::Selectable(name, name == selectedBehaviour))
							{
								selectedBehaviour = name;
								stagedAddedBehaviours.insert(type);
							}
							});
					}

					ImSearch::EndSearch();
				}

				ImGui::EndCombo();
			}

			if (!stagedAddedBehaviours.empty())
			{
				ImGui::BeginListBox("Currently Staged: ");
				for (auto& t : stagedAddedBehaviours)
				{
					ImGui::Selectable(t.name(), false);
				}
				ImGui::EndListBox();

				static char name[MAX_ENTITY_NAME_LENGTH] = "";
				ImGui::InputTextWithHint("Entity name", "Orc? Maybe a Tauren? Certainly not a human.", name, MAX_ENTITY_NAME_LENGTH);
				if (ImGui::Button("Spawn Entity!"))
				{
					auto [entity, empty] = scene->SpawnEntity(name);
					for (auto& t : stagedAddedBehaviours)
					{
						behaviourAdders[t](entity, scene);
					}

					stagedAddedBehaviours.clear();
				}
			}
		}

		static char name[128] = "";
		ImGui::InputTextWithHint("Scene name", "type a scene name before saving!", name, IM_COUNTOF(name));
		if (ImGui::Button("Save scene"))
		{
			serializer->SerializeScene(BehaviorBase::scene, name);
		}
		if (ImGui::Button("Load scene"))
		{
			auto vfs = Core::serviceLocator.Get<ResourceManager>()->GetVFS();
			std::string path = "Scenes/";
			path += name;
			path += ".scene";
			
			serializer->DeserializeScene(vfs->ReadFile(path), BehaviorBase::scene);
		}
	}
}