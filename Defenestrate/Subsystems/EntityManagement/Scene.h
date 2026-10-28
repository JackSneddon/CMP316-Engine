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
		Bucket<T>& GetBucket();

		/// <summary>
		/// Makes a bucket for a particular behaviour.
		/// </summary>
		/// <typeparam name="T">Behaviour.</typeparam>
		/// <returns>Bucket of requested behaviour.</returns>
		template<typename T>
		Bucket<T>& MakeBucket();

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
		std::vector<Behaviour<T>> GetAllOf(Entity& e);

		/// <summary>
		/// Get a particular behaviour from an entity.
		/// </summary>
		/// <typeparam name="T">Behaviour.</typeparam>
		/// <param name="e">Entity to pull from.</param>
		/// <returns>Behaviour handle.</returns>
		template<typename T>
		Behaviour<T> GetBehaviour(Entity& e);
		/// <summary>
		/// Adds a particular behaviour to an entity.
		/// </summary>
		/// <typeparam name="T">Behaviour.</typeparam>
		/// <param name="e">Entity to add to.</param>
		/// <returns>Behaviour handle for new behaviour.</returns>
		template<typename T>
		Behaviour<T> AddBehaviour(Entity& e);

		/// <summary>
		/// Gets the 1st of each of a list of behaviours from an entity.
		/// </summary>
		/// <typeparam name="...T">Behaviours to pull.</typeparam>
		/// <param name="e">Entity to pull from.</param>
		/// <returns>Tuple of behaviour handles.</returns>
		template<typename... T>
		std::tuple<T...> GetBehaviours(Entity& e);
		/// <summary>
		/// Adds each of a list of behaviours to an entity.
		/// </summary>
		/// <typeparam name="...T">Behaviours to add.</typeparam>
		/// <param name="e">Entity to pull add to.</param>
		/// <returns>Tuple of behaviour handles.</returns>
		template<typename... T>
		std::tuple<T...> AddBehaviours(Entity& e);

		/// <summary>
		/// Spawns an entity with given behaviours.
		/// </summary>
		/// <typeparam name="...T">Behaviours to add.</typeparam>
		/// <returns>Entity handle and tuple of behaviour handles.</returns>
		template<typename... T>
		std::pair<Entity&, std::tuple<T...>> SpawnEntity();
		/// <summary>
		/// Spawns a copy of an entity.
		/// </summary>
		/// <typeparam name="...T">Behaviours to get handles for from copy.</typeparam>
		/// <param name="copy">Entity to copy.</param>
		/// <returns>Entity handle and tuple of requested behaviour handles.</returns>
		template<typename... T>
		std::pair<Entity&, std::tuple<T...>> SpawnCopy(Entity& copy);

		/// <summary>
		/// Schedule an entity for destruction.
		/// </summary>
		/// <param name="toDestroy">Entity to destroy.</param>
		void Destroy(Entity& toDestroy);

	private:
		Tub tub;
		std::vector<Entity> entities;
		std::vector<Entity&> entitiesToDestroy;
		size_t maxEntities = 0;
	};
}