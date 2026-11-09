#pragma once
#include "Scene.h"
#include "SceneSerializer.h"

namespace Defenestrate
{
	class Editor
	{
	public:
		using Adder = std::function<void(const Entity& e, Scene* scene)>;

		Editor() = default;
		~Editor() = default;

	public:

		void DrawEditorUI();

		template<typename T> requires std::derived_from<T, BehaviorBase>
		void RegisterBehaviourAdder(Adder a)
		{
			behaviourAdders[typeid(T)] = a;
		}

		void SetSerializer(SceneSerializer* s) { serializer = s; }

	private:
		struct EntityComparator { bool operator()(const Entity& a, const Entity& b) const { return a.id < b.id; } };
		std::map<Entity, std::vector<std::pair<std::type_index, BehaviorBase*>>, EntityComparator> inspectorGroups;

		std::unordered_map<std::type_index, Adder> behaviourAdders;
		std::unordered_set<std::type_index> stagedAddedBehaviours;

		SceneSerializer* serializer;
	};
}