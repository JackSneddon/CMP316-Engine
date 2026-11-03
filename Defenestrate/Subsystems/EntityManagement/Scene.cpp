#include "Scene.h"
#include <algorithm>
#include <Defenestrate/Subsystems/GUI/GUI.h>


namespace Defenestrate
{
	Scene::Scene()
	{
	}

	void Scene::OnLoad()
	{
		BehaviorBase::scene = this;
		static std::function<void(BehaviorBase*)> OnLoadBehaviours = [](BehaviorBase* b) {b->OnLoad(); };
		for (auto& [typeindex, bucket] : tub)
		{
			bucket->ForEach(OnLoadBehaviours);
		}
	}
	
	void Scene::OnStart()
	{
		static std::function<void(BehaviorBase*)> OnStartBehaviours = [](BehaviorBase* b) {b->OnStart(); };
		for (auto& [typeindex, bucket] : tub)
		{
			bucket->ForEach(OnStartBehaviours);
		}
	}
	
	void Scene::OnTick(const float& dt)
	{
		static std::function<void(BehaviorBase*)> OnTickBehaviours = [dt](BehaviorBase* b) {b->OnTick(dt); };
		for (auto& [typeindex, bucket] : tub)
		{
			bucket->ForEach(OnTickBehaviours);
		}
	}

	void Scene::OnWindowMoved()
	{
		static std::function<void(BehaviorBase*)> OnWindowMovedBehaviours = [](BehaviorBase* b) {b->OnWindowMoved(); };
		for (auto& [typeindex, bucket] : tub)
		{
			bucket->ForEach(OnWindowMovedBehaviours);
		}
	}
	
	void Scene::OnPhysicsTick(const float& step)
	{
		static std::function<void(BehaviorBase*)> OnPhysicsTickBehaviours = [step](BehaviorBase* b) {b->OnPhysicsTick(step); };
		for (auto& [typeindex, bucket] : tub)
		{
			bucket->ForEach(OnPhysicsTickBehaviours);
		}
	}
	
	void Scene::OnRender()
	{
		static std::function<void(BehaviorBase*)> OnRenderBehaviours = [](BehaviorBase* b) {b->OnRender(); };
		for (auto& [typeindex, bucket] : tub)
		{
			bucket->ForEach(OnRenderBehaviours);
		}
	}

	void Scene::OnDrawUI()
	{
		static std::function<void(BehaviorBase*)> OnDrawUIBehaviours = [](BehaviorBase* b) {b->OnDrawUI(); };
		for (auto& [typeindex, bucket] : tub)
		{
			bucket->ForEach(OnDrawUIBehaviours);
		}
	}

	void Scene::OnDrawEditor()
	{
		editorGroups.clear();

		for (auto& [typeindex, bucket] : tub)
		{
			std::function<void(BehaviorBase*)> collector = [this, typeindex](BehaviorBase* b) {
				editorGroups[b->entity.id].push_back(std::make_pair(typeindex, b));
				};

			bucket->ForEach(collector);
		}

		for (auto& [entityID, behaviours] : editorGroups)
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

	void Scene::OnExit()
	{
		static std::function<void(BehaviorBase*)> OnExitBehaviours = [](BehaviorBase* b) {b->OnExit(); };
		for (auto& [typeindex, bucket] : tub)
		{
			bucket->ForEach(OnExitBehaviours);
		}
	}

	void Scene::RunScheduledLists()
	{
		// destory scheduled entities
		for (auto& entity : entitiesToDestroy)
		{
			// binary search for entity, since they're sorted
			int left = 0, right = entities.size() - 1;
			int index = -1;
			while (left <= right)
			{
				int mid = left + (right - left) / 2;

				if (entities[mid].id == entity.id)
				{
					index = mid;
					break;
				}
				else if (entities[mid].id < entity.id) left = mid + 1;
				else right = mid - 1;
			}

			// wasm't found
			if (index <0 || index > entities.size()) continue;

			// remove components
			for (auto& [id, bucket] : tub)
			{
				bucket->Remove(entity.id);
			}

			// remove from entities list
			entities.erase(entities.begin() + index);
		}

		entitiesToDestroy.clear();
	}

	void Scene::SetEntityCap(size_t cap)
	{
		maxEntities = cap;
	}

	void Scene::Destroy(const Entity& toDestroy)
	{
		entitiesToDestroy.push_back(toDestroy);
	}
}