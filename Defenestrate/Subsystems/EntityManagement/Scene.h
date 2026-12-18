#pragma once
#include <Defenestrate/common.h>
#include <Defenestrate/types.h>
#include <Defenestrate/macros.h>
#include "Tub.h"
#include "BehaviourBase.h"
#include <tuple>

#define MAX_ENTITY_NAME_LENGTH 32u

namespace Defenestrate
{
	class Scene
	{
		friend class Editor;
		friend class SceneSerializer;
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
		/// Makes buckets for all provided behaviours.
		/// Does not return any buckets.
		/// </summary>
		/// <typeparam name="...T">Types to create buckets for.</typeparam>
		template<typename... T>
		void MakeBuckets()
		{
			(MakeBucket<T>(), ...);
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

			DFS_ERROR("Could not find behaviour: %s for entity: %s", typeid(T).name(), GetName(e).c_str());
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
		/// Adds a particular behaviour to an entity.
		/// Calls OnLoad() on the behaviour.
		/// </summary>
		/// <typeparam name="T">Behaviour.</typeparam>
		/// <param name="e">Entity to add to.</param>
		/// <returns>Behaviour handle for new behaviour.</returns>
		template<typename T, typename... Args>
		Behaviour<T> AddBehaviourLoad(const Entity& e, Args... args)
		{
			auto b = GetBucket<T>().Add(e.id, std::forward<Args>(args)...);
			reinterpret_cast<BehaviorBase*>(&b())->entity = e;
			b().OnLoad();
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
			([behaviours, &i, e, this] <typename B>() {
				std::get<i++>(behaviours) = this->GetBehaviour<B>(e);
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
		/// Adds each of a list of behaviours to an entity.
		/// Calls OnLoad() on each.
		/// </summary>
		/// <typeparam name="...T">Behaviours to add.</typeparam>
		/// <param name="e">Entity to pull add to.</param>
		/// <returns>Tuple of behaviour handles.</returns>
		template<typename... T>
		std::tuple<Behaviour<T>...> AddBehavioursLoad(const Entity& e)
		{
			return std::tuple<Behaviour<T>...>{ this->template AddBehaviourLoad<T>(e)... };
		}

		/// <summary>
		/// Gets a behaviour from an entity, if it has it.
		/// </summary>
		/// <typeparam name="T">Behaviour type.</typeparam>
		/// <param name="e">Entity to check.</param>
		/// <param name="handleOut">Handle to fill if entity has behaviour.</param>
		/// <returns>True if entity has behaviour</returns>
		template<typename T>
		bool TryGetBehaviour(const Entity& e, Behaviour<T>& handleOut)
		{
			if (GetBucket<T>().Has(e.id))
			{
				handleOut = GetBehaviour<T>(e);
				return true;
			}
			return false;
		}

		/// <summary>
		/// Put in on load to require an entity to have a certain behaviour.
		/// Will add a requrired behaviour if the entity doesn't have them.
		/// Useful if your behaviour depends on one other behaviour.
		/// Will call OnLoad on added behaviour.
		/// </summary>
		/// <typeparam name="T">Behaviour required/</typeparam>
		/// <param name="e">Entity behaviour is on</param>
		/// <returns>Behaviour required</returns>
		template<typename T>
		Behaviour<T> RequireJust(const Entity& e)
		{
			Behaviour<T> b;
			if (this->TryGetBehaviour<T>(e, b))
			{
				return b;
			}
			else
			{
				b = this->AddBehaviour<T>(e);
				b().OnLoad();
				return b;
			}
		}

		/// <summary>
		/// Put in on load to require an entity to have certain behaviours.
		/// Will add requrired behaviours if the entity doesn't have them.
		/// Useful if your behaviour depends on other behaviours.
		/// Will call OnLoad on added behaviours.
		/// </summary>
		/// <typeparam name="...T">Behaviours to requrire.</typeparam>
		/// <param name="e">Entity to check.</param>
		/// <returns>Handles for all required behaviours</returns>
		template<typename... T>
		std::tuple<Behaviour<T>...> Require(const Entity& e)
		{
			return std::tuple<Behaviour<T>...>{ RequireJust<T>(e)... };
		}

		/// <summary>
		/// Spawns an entity with given behaviours.
		/// </summary>
		/// <typeparam name="...T">Behaviours to add.</typeparam>
		/// <returns>Entity handle and tuple of behaviour handles.</returns>
		template<typename... T>
		std::pair<Entity, std::tuple<Behaviour<T>...>> SpawnEntity(std::string name)
		{
			if (name.length() > MAX_ENTITY_NAME_LENGTH)
			{
				auto old = name;
				name = old.substr(0, MAX_ENTITY_NAME_LENGTH);
				DFS_WARN("Entity name too long! '%s' has been truncated to '%s'", old.c_str(), name.c_str());
			}
			Entity e = AddEntityAvoidCollisions(name);

			entities[e] = name;

			return std::make_pair(e, AddBehaviours<T...>(e));
		}

		/// <summary>
		/// Spawns an entity with given behaviours.
		/// Calls OnLoad() on the behaviours.
		/// </summary>
		/// <typeparam name="...T">Behaviours to add.</typeparam>
		/// <returns>Entity handle and tuple of behaviour handles.</returns>
		template<typename... T>
		std::pair<Entity, std::tuple<Behaviour<T>...>> SpawnEntityLoad(std::string name)
		{
			if (name.length() > MAX_ENTITY_NAME_LENGTH)
			{
				auto old = name;
				name = old.substr(0, MAX_ENTITY_NAME_LENGTH);
				DFS_WARN("Entity name too long! '%s' has been truncated to '%s'", old.c_str(), name.c_str());
			}
			Entity e = AddEntityAvoidCollisions(name);

			entities[e] = name;

			return std::make_pair(e, AddBehavioursLoad<T...>(e));
		}

		/// <summary>
		/// Spawns an entity with given behaviours
		/// </summary>
		/// <typeparam name="...T">Behaviours to add.</typeparam>
		/// <param name="name">Name of entity.</param>
		/// <param name="forceID">Forced ID to use instead of hashed name.</param>
		/// <returns>Entity handle and tuple of behaviour handles</returns>
		template<typename... T>
		std::pair<Entity, std::tuple<Behaviour<T>...>> SpawnEntity(std::string name, size_t forceID)
		{
			Entity e = {};
			if (name.length() > MAX_ENTITY_NAME_LENGTH)
			{
				auto old = name;
				name = old.substr(0, MAX_ENTITY_NAME_LENGTH);
				DFS_WARN("Entity name too long! '%s' has been truncated to '%s'", old.c_str(), name.c_str());
			}
			e.id = forceID;
			entities[e] = name;

			return std::make_pair(e, AddBehaviours<T...>(e));
		}

		/// <summary>
		/// Spawns a copy of an entity.
		/// </summary>
		/// <typeparam name="...T">Behaviours to get handles for from copy.</typeparam>
		/// <param name="copy">Entity to copy.</param>
		/// <returns>Entity handle and tuple of requested behaviour handles.</returns>
		template<typename... T>
		std::pair<Entity, std::tuple<Behaviour<T>...>> SpawnCopy(const Entity& copy, const std::string& newName)
		{
			auto [entity, newBehaviours] = SpawnEntity<T...>(newName);
			auto copiedBehaviours = GetBehaviours<T...>(copy);

			for (size_t i = 0; i < std::tuple_size<decltype(newBehaviours)>::value; i++)
			{
				std::get<i>(newBehaviours) = std::get<i>(copiedBehaviours);
				std::get<i>(newBehaviours).entity = entity;
			}
			
			return std::make_pair(entity, newBehaviours);
		}

		/// <summary>
		/// Retrieve an entity by its string name
		/// </summary>
		/// <param name="name">string name</param>
		/// <returns>Entity</returns>
		Entity GetEntityByName(const std::string& name)
		{
			auto hash = hasher(name);
			for (auto& [e, n] : entities)
			{
				if (e.id == hash) return e;
			}
			DFS_ERROR("Failed to find entity by name: %s", name);
			return {};
		}

		/// <summary>
		/// Retrieve the name of an entity.
		/// </summary>
		/// <param name="e">Entity</param>
		/// <returns>String name</returns>
		std::string GetName(const Entity& e)
		{
			auto it = entities.find(e);
			if (it == entities.end())
			{
				DFS_ERROR("Tried to get the name of an entity that does not exist!");
				return "";
			}
			return it->second;
		}

		/// <summary>
		/// Update the name of an entity.
		/// </summary>
		/// <param name="e">Entity</param>
		/// <param name="newName">New string name</param>
		void ChangeName(const Entity& e, std::string&& newName)
		{
			auto it = entities.find(e);
			if (it == entities.end())
			{
				DFS_ERROR("Tried to change the name of an entity that does not exist!");
				return;
			}
			it->second = newName;
		}

		/// <summary>
		/// Fills and empty handle, for data retrevial.
		/// </summary>
		/// <typeparam name="T">Behaviour</typeparam>
		/// <param name="handle">Handle to fill</param>
		/// <param name="e">Optional: entity it belongs to</param>
		template<class T>
		void FillHandle(Behaviour<T>& handle, const Entity& e = {0})
		{
			handle.bucket = &tub.GetBucket<T>();
			if (e.id != 0) handle.owner = e.id;
		}

		/// <summary>
		/// Schedule an entity for destruction.
		/// </summary>
		/// <param name="toDestroy">Entity to destroy.</param>
		void Destroy(const Entity& toDestroy);

		/// <summary>
		/// Removes a behaviour from an entity using the behaviours typeid
		/// </summary>
		/// <param name="e">Entity to remove from</param>
		/// <param name="bType">Behaviour to remove</param>
		void RemoveBehaviour(const Entity& e, const std::type_index& bType)
		{
			for (auto& [type, bucket] : tub)
			{
				if (type == bType)
				{
					bucket->Remove(e.id);
				}
			}
		}

		/// <summary>
		/// Removes a behaviour from an entity
		/// </summary>
		/// <typeparam name="T">Behaviour to remove</typeparam>
		/// <param name="e">Entity to remove from</param>
		template <class T>
		void RemoveBehaviour(const Entity& e)
		{
			for (auto& [type, bucket] : tub)
			{
				if (type == typeid(T))
				{
					bucket->Remove(e.id);
				}
			}
		}

	public:
		/// <summary>
		/// resets the scene.
		/// </summary>
		void clear()
		{
			entities.clear();
			entitiesToDestroy.clear();
			tub.EmptyBuckets();
		}
		
	private:
		Entity AddEntityAvoidCollisions(std::string& name);

	private:
		Tub tub;
		struct EntityComparator { bool operator()(const Entity& a, const Entity& b) const { return a.id < b.id; } };
		std::map<Entity, std::string, EntityComparator> entities;
		std::vector<Entity> entitiesToDestroy;
		size_t maxEntities = 0;
		std::hash<std::string> hasher;
	};
}