#pragma once
#include "Scene.h"
#include "SceneSerializer.h"
#include "Defenestrate/Platform/Platform.h"

namespace Defenestrate
{
	class Editor
	{
	public:
		using Adder = std::function<void(const Entity& e, Scene* scene)>;

		Editor() = default;
		~Editor() = default;

	public:
		void OnBegin();
		void DrawEditorUI();
		void DrawEntity(const Entity& entity);
		void DrawInspector(const Entity& entity);
		bool DenyReparent(const size_t& ancestor, size_t self);


		template<typename T> requires std::derived_from<T, BehaviorBase>
		void RegisterBehaviourAdder(Adder a)
		{
			behaviourAdders[typeid(T)] = a;
		}

		void StartPlay();
		void StopPlay();

		bool DenyUpdates() const { return paused || !live; };

	private:
		void CollectAndDrawEntities();
		void NewEntity();
		void SceneSaveLoad();
		void PlayController();

	public:
		bool paused = false;
		bool live = false;
	private:
		struct EntityComparator { bool operator()(const Entity& a, const Entity& b) const { return a.id < b.id; } };
		std::map<Entity, std::vector<std::pair<std::type_index, BehaviorBase*>>, EntityComparator> inspectorGroups;

		std::shared_ptr<SceneSerializer> serializer = nullptr;

		std::unordered_map<std::type_index, Adder> behaviourAdders;
		std::unordered_set<std::type_index> stagedAddedBehaviours;
		std::unordered_set<size_t> drawn;
		std::unordered_map<size_t, std::vector<Entity>> children;
		std::unordered_map<size_t, size_t> parentOf;

		struct Reparent { size_t child; size_t newParent; bool toRoot; };;
		std::optional<Reparent> pendingReparent;

		std::vector<std::byte> blobBeforePlay;
		std::shared_ptr<Platform> platform;

		Entity selected = {0};
		bool inspectorLocked = false;
	};
}