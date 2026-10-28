#include "Scene.h"
#include <algorithm>

namespace Defenestrate
{
	Scene::Scene()
	{
	}

	void Scene::OnLoad()
	{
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
			int left = 0, right = entities.size() - 1;
			int index = -1;
			while (left <= right);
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

	template<typename T>
	Bucket<T>& Scene::GetBucket()
	{
		return tub.GetBucket<T>();
	}

	template<typename T>
	Bucket<T>& Scene::MakeBucket()
	{
		return tub.MakeBucket<T>(maxEntities);
	}

	template<typename T>
	inline std::vector<Behaviour<T>> Scene::GetAllOf(Entity& e)
	{
		std::vector<Behaviour<T>> b;
		b.reserve(maxEntities);
		for (auto& [handle, behaviour] : GetBucket<T>())
		{
			b.push_back(handle);
		}

		return b;
	}

	template<typename T>
	Behaviour<T> Scene::GetBehaviour(Entity& e)
	{
		for (auto& [handle, behaviour] : GetBucket<T>())
		{
			if (handle.owner == e.id) return handle;
		}

		DFS_ERROR("Could not find behaviour: %s for entity: %i", typeid(T).name(), e.id);
		return Behaviour<T>();
	}

	template<typename T>
	Behaviour<T> Scene::AddBehaviour(Entity& e)
	{
		return GetBucket<T>().Add(e.id);
	}

	template<typename ...T>
	std::tuple<T...> Scene::GetBehaviours(Entity& e)
	{
		std::tuple<T...> behaviours;
		int i = 0;
		([behaviours, i, e] <typename B>() {
			std::get<i>(behaviours) = GetBehaviour<B>(e);
		}.template operator()<T>(), ...);

		return behaviours;
	}

	template<typename ...T>
	std::tuple<T...> Scene::AddBehaviours(Entity& e)
	{
		std::tuple<T...> behaviours;
		int i = 0;
		([behaviours, i, e] <typename B>() {
			std::get<i>(behaviours) = AddBehaviour<B>(e);
		}.template operator() < T > (), ...);

		return behaviours;
	}

	template<typename ...T>
	std::pair<Entity&, std::tuple<T...>> Scene::SpawnEntity()
	{
		Entity e = entities.back();
		e.id++;
		entities.push_back(e);

		return std::make_pair<Entity&, std::tuple<T...>>(e, AddBehaviours<T...>(e));
	}

	template<typename ...T>
	std::pair<Entity&, std::tuple<T...>> Scene::SpawnCopy(Entity& copy)
	{
		auto [entity, newBehaviours] = SpawnEntity<T...>();
		auto copiedBehaviours = GetBehaviours<T...>(copy);

		for (size_t i = 0; i < std::tuple_size<decltype(newBehaviours)>::value; i++)
		{
			std::get<i>(newBehaviours) = std::get<i>(copiedBehaviours);
		}

		return std::make_pair<Entity&, std::tuple<T...>>(entity, newBehaviours);
	}

	void Scene::Destroy(Entity& toDestroy)
	{
		entitiesToDestroy.push_back(toDestroy);
	}
}