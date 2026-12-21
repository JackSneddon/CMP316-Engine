#include "Scene.h"
#include <algorithm>
#include <Defenestrate/Core/Core.h>
#include <thread>

namespace Defenestrate
{
	Scene::Scene()
	{
	}

	void Scene::OnLoad()
	{
		Core::serviceLocator.Get<PhysicsSystem>()->Reset();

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
			/*
			*int left = 0, right = entities.size() - 1;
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
			*/
			std::thread::id t = std::this_thread::get_id();
			for (auto& [index,bucket] : tub)
			{
				DFS_TRACE("Remove %s from: %s ON ID: %i", GetName(entity).c_str(), index.name(), t._Get_underlying_id());
				bucket->Remove(entity.id);
			}
			DFS_TRACE("Eraase %s ON ID: %i", GetName(entity).c_str(), t._Get_underlying_id());
			entities.erase(entity);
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

	Entity Scene::AddEntityAvoidCollisions(std::string& name)
	{
		int col = 0;
		Entity e = {};
		e.id = hasher(name);

		// ensure no hash collision
		while (entities.contains(e))
		{
			e.id = hasher(name + "(" + std::to_string(++col) + ")");
		}

		// if there was no collision, don't bother with numbers
		if (col==0) return e;

		std::string ext = "(" + std::to_string(col) + ")";

		// make sure new name isn't too long
		if (name.length()+ext.length() > MAX_ENTITY_NAME_LENGTH)
		{
			auto old = name + ext;
			name = old.substr(0, MAX_ENTITY_NAME_LENGTH-ext.length()) + ext;
			DFS_WARN("Entity name too long! '%s' has been truncated to '%s'", old.c_str(), name.c_str());
		}
		else
		{
			name = name + ext;
		}

		return e;
	}
}