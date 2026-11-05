#pragma once
#include "Scene.h"
#include <Defenestrate/common.h>

namespace Defenestrate
{
	class SceneSerializer
	{
		struct SceneHeader
		{
			char id[6] = "SCENE";
			// name of this scene
			char sceneName[63];
			// number of behaviours this scene uses
			uint32_t numBehaviours;
		};

		struct BehaviourDef
		{
			// name of the behaviour from type_info
			char name[63];
			// internal file id for this behaviour that entities can reference to
			uint64_t internalID;
			// size of the data this behaviour uses
			uint32_t size;
		};

		struct EntityDef
		{// entity ID is not listed, entities are written to / read from in order 0 -> ...
			// size of this entity in bytes
			uint32_t mySize;

			/// <summary>
			/// list of behavior data and their behaviour ID
			/// </summary>
			std::vector<std::pair<uint64_t, std::vector<std::byte>>> behavioursToData;
		};

		friend class Core;
		friend class Editor;
	public:
		using BehaviourSerializer = std::function<std::vector<std::byte>(BehaviorBase* b)>;

		SceneSerializer() = default;
		~SceneSerializer() = default;

	public:
		template<class T> requires std::derived_from<T, BehaviorBase>
		void RegisterBehaviourSerializer(BehaviourSerializer&& bs, uint32_t size)
		{
			bSers[typeid(T)] = { size, bs };
		}

	protected:
		void SerializeScene(Scene* scene, const std::string& name = "Default");
		Scene DeserializeScene(std::vector<std::byte>&& blob);


	protected:
		struct EntityComparator { bool operator()(const Entity& a, const Entity& b) const { return a.id < b.id; } };
		std::map<Entity, std::vector<std::pair<std::type_index, BehaviorBase*>>, EntityComparator> entityAndBehaviours;

		std::map<std::type_index, std::pair<uint32_t, BehaviourSerializer>> bSers;
		std::hash<std::string_view> behaviourHasher;
	};

}