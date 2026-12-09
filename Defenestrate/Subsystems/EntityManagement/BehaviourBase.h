#pragma once
#include <unordered_set>

namespace Defenestrate { template<class T> struct BucketHandle; }

template<typename T> using Behaviour = Defenestrate::BucketHandle<T>;

namespace Defenestrate
{
	struct Entity
	{
		size_t id;
	};

	class BehaviorBase
	{
		friend class Scene;
		friend class Editor;
		friend class SceneSerializer;
		friend class SceneManager;
		friend class GUI;
	public:
		virtual ~BehaviorBase() = default;

		/// <summary>
		/// Runs when the scene has loaded.
		/// </summary>
		virtual void OnLoad() {};
		/// <summary>
		/// Runs when the scene begins playing.
		/// </summary>
		virtual void OnStart() {};
		/// <summary>
		/// Runs every frame, variable timestep
		/// </summary>
		/// <param name="dt">delta time between this frame and last.</param>
		virtual void OnTick(const float& dt) {};
		/// <summary>
		/// Called as a window is moved.
		/// </summary>
		virtual void OnWindowMoved() {};
		/// <summary>
		/// Runs every fixed timestep.
		/// </summary>
		/// <param name="step">timestep of the physics system.</param>
		virtual void OnPhysicsTick(const float& step) {};
		/// <summary>
		/// Runs before objects are rendered.
		/// </summary>
		virtual void OnRender() {};
		/// <summary>
		/// Runs before UI is drawn, put UI draw calls here
		/// </summary>
		virtual void OnDrawUI() {};
		/// <summary>
		/// Runs after UI is drawn.
		/// Draws the editor tab for this entity.
		/// </summary>
		virtual void OnDrawEditor() {};
		/// <summary>
		/// Runs when the scene is closing.
		/// </summary>
		virtual void OnExit() {};
		/// <summary>
		/// Get the entity that owns this behaviour.
		/// </summary>
		/// <returns>Entity index.</returns>
		virtual const Entity Owner() const { return entity; }

		// serialization

		/// <summary>
		/// Serializes the behaviour.
		/// Never serialize a ptr or behaviour reference.
		/// </summary>
		/// <returns>Data blob repreesenting this behaviours data.</returns>
		virtual std::vector<std::byte> Serialize() { return {}; };
		/// <summary>
		/// Creates and adds a behaviour from a blob.
		/// </summary>
		/// <param name="blob">>Behaviour data blob.</param>
		virtual void DeSerialize(std::vector<std::byte>&& blob) {};

	protected:
		inline static Scene* scene = nullptr;
		Entity entity;
	};
}