#include "Scene.h"

namespace Defenestrate
{
	void Scene::OnLoad()
	{
		tub.
	}
	
	void Scene::OnStart()
	{

	}
	
	void Scene::OnTick(const float& dt)
	{

	}
	
	void Scene::OnPhysicsTick(const float& step)
	{

	}
	
	void Scene::OnRender()
	{

	}

	void Scene::OnDrawUI()
	{

	}

	void Scene::OnExit()
	{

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