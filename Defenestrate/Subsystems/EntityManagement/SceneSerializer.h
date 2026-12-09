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
			// number of entities in this scene
			uint32_t numEntities;
		};

		struct BehaviourDef
		{
			// name of the behaviour from type_info
			char name[63];
			// internal file id for this behaviour that entities can reference to
			uint64_t internalID;
		};

		struct EntityDef
		{// entity ID is not listed, entities are written to / read from in order 0 -> ...
			// size of this entities behaviour data in bytes
			uint32_t mySize;
			// id of the entity from its original hasher
			uint64_t id;
			// string name of the entity
			char name[MAX_ENTITY_NAME_LENGTH];

			/// <summary>
			/// list of behavior IDs, their data size, and their data
			/// </summary>
			std::vector<std::tuple<uint64_t, uint32_t, std::vector<std::byte>>> behaviourIDSizeData;
		};

		friend class Core;
		friend class Editor;
		friend class SceneManager;
	public:
		using BehaviourSerializer = std::function<std::vector<std::byte>(BehaviorBase* b)>;
		using BehaviourDeSerializer = std::function<void(const Entity& e, std::vector<std::byte>&& blob, Scene* scene)>;

		SceneSerializer() = default;
		~SceneSerializer() = default;

	public:
		template<class T> requires std::derived_from<T, BehaviorBase>
		void RegisterBehaviourSerializer()
		{
			bSers[typeid(T)] = [](BehaviorBase* b) ->std::vector<std::byte> {return reinterpret_cast<T*>(b)->Serialize(); };
		}

		template<class T> requires std::derived_from<T, BehaviorBase>
		void RegisterBehaviourDeSerializer()
		{
			bDeSers[behaviourHasher(typeid(T).name())] = [](const Entity& e, std::vector<std::byte>&& blob, Scene* scene) {
				auto b = scene->AddBehaviour<T>(e);
				b().DeSerialize(std::move(blob));
				};
		}

		inline static void Insert(const void* entry, const size_t& size, std::vector<std::byte>& data)
		{
			const char* e = static_cast<const char*>(entry);
			for (size_t i = 0; i < size; i++)
			{
				data.push_back(static_cast<std::byte>(e[i]));
			}
		}

		inline static void ReadFrom(void* dst, const size_t size, std::istream& stream)
		{
			stream.read(reinterpret_cast<char*>(dst), size);
		}

	protected:
		/// <summary>
		/// Create a .SCENE file from a scene.
		/// </summary>
		/// <param name="scene">Scene to serialize</param>
		/// <param name="name">Scene name</param>
		std::vector<std::byte> SerializeScene(Scene* scene, const std::string& name = "Default");
		/// <summary>
		/// Create a scene from a .SCENE file.
		/// Expects all behaviours to be already registered on the scene.
		/// </summary>
		/// <param name="blob">Scene file data, read from VFS.</param>
		/// <param name="scene">Scene to fill with this data.</param>
		void DeserializeScene(std::vector<std::byte>&& blob, Scene* scene);


	protected:
		struct EntityComparator { bool operator()(const Entity& a, const Entity& b) const { return a.id < b.id; } };
		std::map<Entity, std::vector<std::pair<std::type_index, BehaviorBase*>>, EntityComparator> entityAndBehaviours;

		std::map<std::type_index, BehaviourSerializer> bSers;
		std::map<uint64_t,BehaviourDeSerializer> bDeSers;
		std::hash<std::string_view> behaviourHasher;
	};

}