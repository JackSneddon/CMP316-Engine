#include "Editor.h"
#include <Defenestrate/Subsystems/GUI/GUI.h>
#include <Defenestrate/Core/Core.h>
#include <Defenestrate/DefenestrateBehaviours.h>
#include <Defenestrate/Application/App.h>
#include <Defenestrate/Subsystems/EntityManagement/SceneManager.h>

namespace Defenestrate
{

	void Editor::OnBegin()
	{
		serializer = DFS_SCENE_MAN->serializer;
		blobBeforePlay = std::move(serializer->SerializeScene(DFS_SCENE, "TEMP_DO_NOT_TOUCH"));
		platform = Core::serviceLocator.Get<Platform>();

		DFS_INPUT->SetBlockInput(true);
	}

	void Editor::DrawEditorUI()
	{

		CollectAndDrawEntities();
		NewEntity();
		SceneSaveLoad();
		PlayController();

	}

	void Editor::NewEntity()
	{
		// colours
		ImColor clickableButton = ImGui::GetStyle().Colors[ImGuiCol_CheckMark];
		ImColor unclickableButton = ImGui::GetStyle().Colors[ImGuiCol_ButtonHovered];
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
					auto [entity, empty] = DFS_SCENE->SpawnEntity(name);
					for (auto& t : stagedAddedBehaviours)
					{
						behaviourAdders[t](entity, DFS_SCENE);
					}

					stagedAddedBehaviours.clear();
				}
			}
		}
		ImGui::End();

	}

	void Editor::SceneSaveLoad()
	{
		ImGui::Begin("Scene save/load");
		
		if (ImGui::CollapsingHeader("Load"))
		{
			auto vfs = Core::serviceLocator.Get<ResourceManager>()->GetVFS();
			std::vector<std::string> scenes = vfs->GetItemsOfTypeInSubdir("Scenes", "scene");
			Defenestrate::GUI::TextSearch("Scene path: ", "Select a scene to load", scenes.data(), scenes.size(), [&](const char* n) {
				auto d = vfs->ReadFile(n);
				if (d.empty()) return;

				DFS_SCENE->OnExit();
				serializer->DeserializeScene(std::move(d), DFS_SCENE);
				DFS_SCENE->OnLoad();

				});
		}

		if (ImGui::CollapsingHeader("Save"))
		{
			static char name[128] = "";
			ImGui::InputTextWithHint("Scene name", "type a scene name before saving!", name, IM_COUNTOF(name));

			if (ImGui::Button("Save scene"))
			{
				serializer->SerializeScene(DFS_SCENE, name);
			}
		}


		
		ImGui::End();
	}

	void Editor::PlayController()
	{
		// colours
		ImColor clickableButton = ImGui::GetStyle().Colors[ImGuiCol_CheckMark];
		ImColor unclickableButton = ImGui::GetStyle().Colors[ImGuiCol_ButtonHovered];
		ImGui::Begin("Play controller");

		ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)(clickableButton));
		ImGui::PushStyleColor(ImGuiCol_ButtonHovered, (ImVec4)(clickableButton));
		ImGui::PushStyleColor(ImGuiCol_ButtonActive, (ImVec4)(clickableButton));
		if (ImGui::Button(live ? "#" : ">", { 25,25 }))
		{
			if (live) // was live, now not
			{
				StopPlay();
			}
			else // was not live, now play
			{
				StartPlay();
			}
		}
		ImGui::SameLine();
		ImGui::PopStyleColor(3);
		ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)(!paused ? clickableButton : unclickableButton));
		ImGui::PushStyleColor(ImGuiCol_ButtonHovered, (ImVec4)(!paused ? clickableButton : unclickableButton));
		ImGui::PushStyleColor(ImGuiCol_ButtonActive, (ImVec4)(!paused ? clickableButton : unclickableButton));
		if (ImGui::Button("||", { 25,25 }))
		{
			paused ^= true;
			DFS_INPUT->SetBlockInput(paused);
		}
		ImGui::PopStyleColor(3);
		ImGui::Text("FPS: %f", platform->GetFPS());

		if (ImGui::Button("Close App"))
		{
			App::StopApp();
		}

		ImGui::End();
	}

	void Editor::CollectAndDrawEntities()
	{
		// colours
		ImColor clickableButton = ImGui::GetStyle().Colors[ImGuiCol_CheckMark];
		ImColor unclickableButton = ImGui::GetStyle().Colors[ImGuiCol_ButtonHovered];

		inspectorGroups.clear();
		auto* scene = DFS_SCENE;

		// collect and group behaviours to entities
		for (auto& [typeindex, bucket] : scene->tub)
		{
			std::function<void(BehaviorBase*)> collector = [this, typeindex](BehaviorBase* b) {
				inspectorGroups[b->entity].push_back(std::make_pair(typeindex, b));
				};

			bucket->ForEach(collector);
		}


		// display all the behaviours under each entity
		ImGui::Begin("Entities");

		std::unordered_map<size_t, Entity> byId;
		for (auto& [entity, behaviours] : inspectorGroups) byId.emplace(entity.id, entity);

		children.clear();
		parentOf.clear();
		std::vector<Entity> roots;
		for (auto& [entity, behaviours] : inspectorGroups)
		{
			bool hasParent = false;
			size_t parentId = 0;

			for (auto& [type, b] : behaviours)
			{
				if (type == typeid(Transform))
				{
					auto parent = static_cast<Transform*>(b)->GetParent();
					parentId = parent.owner;
					hasParent = static_cast<bool>(parent);
					break;
				}
			}

			if (hasParent) { children[parentId].push_back(entity); parentOf[entity.id] = parentId; }
			else roots.push_back(entity);
		}



		drawn.clear();

		// entities left over either don't have parents or don't have transforms
		for (const Entity& root : roots) DrawEntity(root);


		// unparent dragged entity
		ImGui::Selectable("[DROP HERE TO UNPARENT]", false, 0, ImVec2(0.f, 50.f));
		if (ImGui::BeginDragDropTarget())
		{
			if (const ImGuiPayload* p = ImGui::AcceptDragDropPayload("ENTITY_REPARENT")) pendingReparent = Reparent{ *static_cast<const size_t*>(p->Data), 0, true };
			ImGui::EndDragDropTarget();
		}

		// consolidate reparent
		if (pendingReparent)
		{
			auto t = scene->GetBehaviour<Transform>({ pendingReparent->child });

			if (pendingReparent->toRoot)
			{
				t().SetParentKeep({});
			}
			else
			{
				t().SetParentKeep(scene->GetBehaviour<Transform>({ pendingReparent->newParent }));
			}
		}
		pendingReparent = {};

		// listing and modifying behaviours
		DrawInspector(selected);
	}

	// false if ancestor is above self in heirarchy
	// true if would cause a cyclical parent
	bool Editor::DenyReparent(const size_t& ancestor, size_t self)
	{
		for (size_t g = 0; g <= parentOf.size(); ++g) // preincr is important do not cahnge Jack!!!!!!!!
		{
			if (self == ancestor) return true;
			auto it = parentOf.find(self);
			if (it == parentOf.end()) return false;
			self = it->second;
		}
		return true;
	}

	void Editor::DrawEntity(const Entity& entity)
	{
		auto* scene = DFS_SCENE;

		if (!drawn.insert(entity.id).second) return;

		ImGui::PushID(entity.id);

		bool open = ImGui::TreeNodeEx("Entity", ImGuiTreeNodeFlags_DrawLinesFull, "Entity: %s", scene->GetName(entity).c_str());

		// select entity for inspection
		if (ImGui::IsItemToggledOpen() && open && !inspectorLocked) selected = entity;

		// only drag drop this entity if it has a transform
		Behaviour<Transform> dummy;
		if (scene->TryGetBehaviour(entity, dummy))
		{
			// drag source is this entity
			if (ImGui::BeginDragDropSource())
			{
				ImGui::SetDragDropPayload("ENTITY_REPARENT", &entity.id, sizeof(entity.id));
				ImGui::Text("Moving: %s", scene->GetName(entity).c_str());
				ImGui::EndDragDropSource();
			}

			// drop target is this entity
			if (ImGui::BeginDragDropTarget())
			{
				if (const ImGuiPayload* p = ImGui::AcceptDragDropPayload("ENTITY_REPARENT"))
				{
					size_t dragged = *static_cast<const size_t*>(p->Data);
					if (!DenyReparent(dragged, entity.id)) pendingReparent = Reparent{ dragged, entity.id, false };
				}
				ImGui::EndDragDropTarget();
			}
		}

		if (open)
		{
			// children
			if (auto it = children.find(entity.id); it != children.end())
			{
				//ImGui::SeparatorText("Children");
				for (const auto& child : it->second) DrawEntity(child);
			}

			ImGui::TreePop();
		}
		ImGui::PopID();
	}
	
	void Editor::DrawInspector(const Entity& entity)
	{
		auto* scene = DFS_SCENE;

		// displaying behaviours
		bool valid = scene->entities.contains(entity);
		
		ImGui::Begin("Inspector");

		if (valid)
		{
			// allow name change
			static char changedName[MAX_ENTITY_NAME_LENGTH] = "";
			static bool submit = false;
			ImGui::InputTextWithHint("Entity name", scene->GetName(entity).c_str(), changedName, MAX_ENTITY_NAME_LENGTH);
			if (ImGui::Button("Change Name"))
			{
				scene->ChangeName(entity, std::move(std::string(changedName)));
			}

			auto name = "Inspecting: " + scene->GetName(entity);
			ImGui::Text(name.c_str());
			ImGui::SameLine();
			ImGui::Checkbox("Lock", &inspectorLocked);
			auto& behaviours = inspectorGroups.at(entity);
			for (auto& [type, b] : behaviours)
			{
				ImGui::PushID(b);
				if (ImGui::TreeNodeEx(type.name(), ImGuiTreeNodeFlags_DrawLinesFull))
				{
					b->OnDrawEditor();

					ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.98f, 0.29f, 0.20f, 1.00f));
					if (ImGui::SmallButton("Delete Behaviour"))
					{
						scene->RemoveBehaviour(entity, type);
					}
					ImGui::PopStyleColor();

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
						ImSearch::SearchableItem(type.name(), [adder, entity, scene](const char* name)
							{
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

			ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.98f, 0.29f, 0.20f, 1.00f));
			if (ImGui::Button("DELETE ENTITY"))
			{
				// reparent all children upwards
				if (auto it = children.find(entity.id); it != children.end())
				{
					auto t = scene->GetBehaviour<Transform>(entity)().GetParent();
					for (const auto& c : it->second)
					{
						scene->GetBehaviour<Transform>(c)().SetParent(t);
					}
				}
				scene->Destroy(entity);
				selected = { 0 };
			}
			ImGui::PopStyleColor();
		}

		ImGui::End();
	}

	void Editor::StartPlay()
	{
		paused = false;
		live = true;
		DFS_INPUT->SetBlockInput(false);

		// save scene
		blobBeforePlay = std::move(serializer->SerializeScene(DFS_SCENE, "TEMP_DO_NOT_TOUCH"));
		// exit scene
		DFS_SCENE->OnExit();
		// reload scene
		auto newBlob = blobBeforePlay;
		serializer->DeserializeScene(std::move(newBlob), DFS_SCENE);
		// load and start
		DFS_SCENE->OnLoad();
		DFS_SCENE->OnStart();

		// unblock input
		DFS_INPUT->SetBlockInput(false);

	}

	void Editor::StopPlay()
	{
		paused = true;
		live = false;
		// exit scene
		DFS_SCENE->OnExit(); 
		DFS_INPUT->SetBlockInput(true);
		// load the scene
		serializer->DeserializeScene(std::move(blobBeforePlay), DFS_SCENE);
		// load new scene for editors
		DFS_SCENE->OnLoad();
		// unblock input
		DFS_INPUT->SetBlockInput(true);
	}
}