#include "Scene.h"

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

	template<typename T>
	Bucket<T>& Scene::GetBucket()
	{

	}

	template<typename T>
	inline std::vector<Behaviour<T>> Scene::GetAllOf(Entity& e)
	{
		return std::vector<Behaviour<T>>();
	}

	template<typename T>
	Behaviour<T> Scene::GetBehaviour(Entity& e)
	{
		return Behaviour<T>();
	}

	template<typename T>
	Behaviour<T> Scene::AddBehaviour(Entity& e)
	{
		return Behaviour<T>();
	}

	template<typename ...T>
	std::tuple<T...> Scene::GetBehaviours(Entity& e)
	{
		return std::tuple<T...>();
	}

	template<typename ...T>
	std::tuple<T...> Scene::AddBehaviours(Entity& e)
	{
		return std::tuple<T...>();
	}

	template<typename ...T>
	std::pair<Entity&, std::tuple<T...>> Scene::SpawnEntity()
	{
		return std::pair<Entity&, std::tuple<T...>>();
	}

	template<typename ...T>
	std::pair<Entity&, std::tuple<T...>> Scene::SpawnCopy(Entity& copy)
	{
		return std::pair<Entity&, std::tuple<T...>>();
	}

	void Scene::Destroy(Entity& toDestroy)
	{
	}
}