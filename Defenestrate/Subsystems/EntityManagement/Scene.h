#pragma once
#include <Defenestrate/common.h>
#include <Defenestrate/types.h>
#include <Defenestrate/macros.h>
#include "Tub.h"
#include "BehaviourBase.h"

namespace Defenestrate
{
	class Scene
	{
	public:
		Scene();
		~Scene() = default;

	public: // scene calls

		/// <summary>
		/// Call when the scene is loaded from files.
		/// </summary>
		void OnLoad();
		/// <summary>
		/// Call before the first frame.
		/// </summary>
		void OnStart();
		/// <summary>
		/// Call every frame.
		/// </summary>
		/// <param name="dt">Time since last frame.</param>
		void OnTick(const float& dt);
		/// <summary>
		/// Called as a window moves.
		/// </summary>
		void OnWindowMoved();
		/// <summary>
		/// Call every fixed physics timestep
		/// </summary>
		/// <param name="step">Fixed timestep.</param>
		void OnPhysicsTick(const float& step);
		/// <summary>
		/// Call just before/on rendering of entities.
		/// </summary>
		void OnRender();
		/// <summary>
		/// Call after render.
		/// Draws UI from entities.
		/// </summary>
		void OnDrawUI();
		/// <summary>
		/// Call after draw UI.
		/// Draw each entities editor panel.
		/// </summary>
		void OnDrawEditor();
		/// <summary>
		/// Call when the scene is exited.
		/// </summary>
		void OnExit();
		/// <summary>
		/// Run through all the deferred commands.
		/// Like destorying entities.
		/// </summary>
		void RunScheduledLists();
	public: // entity management

		/// <summary>
		/// Gets the bucket for a particular behaviour.
		/// </summary>
		/// <typeparam name="T">Behvaiour.</typeparam>
		/// <returns>Bucket of requested behaviour.</returns>
		template<typename T>
		Bucket<T>& GetBucket()
		{
			return tub.GetBucket<T>();
		}

		/// <summary>
		/// Makes a bucket for a particular behaviour.
		/// </summary>
		/// <typeparam name="T">Behaviour.</typeparam>
		/// <returns>Bucket of requested behaviour.</returns>
		template<typename T>
		Bucket<T>& MakeBucket()
		{
			return tub.MakeBucket<T>(maxEntities);
		}

		/// <summary>
		/// Set the max number of entites a bucket can hold.
		/// </summary>
		/// <param name="cap">Capacity.</param>
		void SetEntityCap(size_t cap);

		/// <summary>
		/// Gets all of a particular behaviour from an entity.
		/// </summary>
		/// <typeparam name="T">Behaviour.</typeparam>
		/// <param name="e">Entity to pull from.</param>
		/// <returns>Vector of behaviours.</returns>
		template<typename T>
		std::vector<Behaviour<T>> GetAllOf(const Entity& e)
		{
			std::vector<Behaviour<T>> b;
			b.reserve(maxEntities);
			for (auto& [handle, behaviour] : GetBucket<T>())
			{
				b.push_back(handle);
			}

			return b;
		}

		/// <summary>
		/// Get a particular behaviour from an entity.
		/// </summary>
		/// <typeparam name="T">Behaviour.</typeparam>
		/// <param name="e">Entity to pull from.</param>
		/// <returns>Behaviour handle.</returns>
		template<typename T>
		Behaviour<T> GetBehaviour(const Entity& e)
		{
			for (auto& [handle, behaviour] : GetBucket<T>())
			{
				if (handle.owner == e.id) return handle;
			}

			DFS_ERROR("Could not find behaviour: %s for entity: %i", typeid(T).name(), e.id);
			return Behaviour<T>();
		}

		/// <summary>
		/// Adds a particular behaviour to an entity.
		/// </summary>
		/// <typeparam name="T">Behaviour.</typeparam>
		/// <param name="e">Entity to add to.</param>
		/// <returns>Behaviour handle for new behaviour.</returns>
		template<typename T, typename... Args>
		Behaviour<T> AddBehaviour(const Entity& e, Args... args)
		{
			auto b = GetBucket<T>().Add(e.id, std::forward<Args>(args)...);
			reinterpret_cast<BehaviorBase*>(&b())->entity = e;
			return b;
		}

		/// <summary>
		/// Gets the 1st of each of a list of behaviours from an entity.
		/// </summary>
		/// <typeparam name="...T">Behaviours to pull.</typeparam>
		/// <param name="e">Entity to pull from.</param>
		/// <returns>Tuple of behaviour handles.</returns>
		template<typename... T>
		std::tuple<Behaviour<T>...> GetBehaviours(const Entity& e)
		{
			std::tuple<Behaviour<T>...> behaviours;
			int i = 0;
			([behaviours, i, e, this] <typename B>() {
				std::get<i>(behaviours) = this->GetBehaviour<B>(e);
			}.template operator() < T > (), ...);

			return behaviours;
		}

		/// <summary>
		/// Adds each of a list of behaviours to an entity.
		/// </summary>
		/// <typeparam name="...T">Behaviours to add.</typeparam>
		/// <param name="e">Entity to pull add to.</param>
		/// <returns>Tuple of behaviour handles.</returns>
		template<typename... T>
		std::tuple<Behaviour<T>...> AddBehaviours(const Entity& e)
		{
			return std::tuple<Behaviour<T>...>{ this->template AddBehaviour<T>(e)... };
		}

		/// <summary>
		/// Spawns an entity with given behaviours.
		/// </summary>
		/// <typeparam name="...T">Behaviours to add.</typeparam>
		/// <returns>Entity handle and tuple of behaviour handles.</returns>
		template<typename... T>
		std::pair<Entity, std::tuple<Behaviour<T>...>> SpawnEntity()
		{
			Entity e = {};
			if (!entities.empty()) e = entities.back();
			e.id++;
			entities.push_back(e);

			return std::make_pair(e, AddBehaviours<T...>(e));
		}

		/// <summary>
		/// Spawns a copy of an entity.
		/// </summary>
		/// <typeparam name="...T">Behaviours to get handles for from copy.</typeparam>
		/// <param name="copy">Entity to copy.</param>
		/// <returns>Entity handle and tuple of requested behaviour handles.</returns>
		template<typename... T>
		std::pair<Entity, std::tuple<Behaviour<T>...>> SpawnCopy(const Entity& copy)
		{
			auto [entity, newBehaviours] = SpawnEntity<T...>();
			auto copiedBehaviours = GetBehaviours<T...>(copy);

			for (size_t i = 0; i < std::tuple_size<decltype(newBehaviours)>::value; i++)
			{
				std::get<i>(newBehaviours) = std::get<i>(copiedBehaviours);
				std::get<i>(newBehaviours).entity = entity;
			}

			return std::make_pair(entity, newBehaviours);
		}

		/// <summary>
		/// Schedule an entity for destruction.
		/// </summary>
		/// <param name="toDestroy">Entity to destroy.</param>
		void Destroy(const Entity& toDestroy);

	private:
		Tub tub;
		std::vector<Entity> entities;
		std::vector<Entity> entitiesToDestroy;
		size_t maxEntities = 0;

		// only used in editor mode
		std::map<size_t, std::vector<std::pair<std::type_index, BehaviorBase*>>> editorGroups;
	};
}