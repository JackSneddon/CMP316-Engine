#include "SceneSerializer.h"
#include <filesystem>
#include <fstream>
#include <iostream>

namespace Defenestrate
{

	void SceneSerializer::SerializeScene(Scene* scene, const std::string& name)
	{
		// create scene header
		SceneHeader head = {};
		strncpy(head.sceneName, name.c_str(), sizeof(head.sceneName)-1); // copy scene name into header
		head.numBehaviours = scene->tub.Size();

		// create behaviour defs and bucket entities
		std::vector<BehaviourDef> bDefs;
		entityAndBehaviours.clear();
		for (auto& [type, bucket] : scene->tub)
		{
			// create behaviour def
			BehaviourDef def = {};
			strncpy(def.name, type.name(), sizeof(def.name) - 1); // copy name in
			def.internalID = behaviourHasher(type.name());

			auto it = bSers.find(type);
			DFS_ASSERT_MSG(it != bSers.end(), "Tried to serialise a behaviour with no registered serialiser");
			def.size = it->second.first;
			bDefs.push_back(def);

			// bucket entities
			std::function<void(BehaviorBase*)> collector = [&](BehaviorBase* b) {
				entityAndBehaviours[b->entity].push_back({type,b});
				};

			bucket->ForEach(collector);
		}

		// make entity defs
		std::vector<EntityDef> eDefs;
		for (auto& [entity, behaviours] : entityAndBehaviours)
		{
			EntityDef def = {};
			def.mySize = 0;

			// for each behaviour serialize it and add it to this entity
			for (auto& [id, behaviour] : behaviours)
			{
				auto it = bSers.find(id);
				DFS_ASSERT_MSG(it != bSers.end(), "Tried to serialise a behaviour with no registered serialiser");
				auto data = it->second.second(behaviour);

				def.mySize += (data.size() * sizeof(std::byte)) + sizeof(uint64_t);

				def.behavioursToData.push_back(std::make_pair(
					behaviourHasher(id.name()), // behaviour id
					std::move(data) // data
				));

				eDefs.push_back(def);
			}
		}


		// write all this to a file
		std::ofstream out("Resources/Scenes/" + name + ".scene", std::ios::binary);
		DFS_ASSERT_MSG(out.is_open(), "Failed to open scene file");
		
		// write header
		out.write(reinterpret_cast<const char*>(&head.id), sizeof(char) * 6);
		out.write(reinterpret_cast<const char*>(&head.sceneName), sizeof(char) * 63);
		out.write(reinterpret_cast<const char*>(&head.numBehaviours), sizeof(uint32_t));

		// write each behaviour def
		for (auto& def : bDefs)
		{
			out.write(reinterpret_cast<const char*>(&def.name), sizeof(char)*63);
			out.write(reinterpret_cast<const char*>(&def.internalID), sizeof(uint64_t));
			out.write(reinterpret_cast<const char*>(&def.size), sizeof(uint32_t));
		}

		// write out each entity
		for (auto& def : eDefs)
		{
			// write size
			out.write(reinterpret_cast<const char*>(&def.mySize), sizeof(EntityDef::mySize));

			for (auto& [id, data] : def.behavioursToData)
			{
				out.write(reinterpret_cast<const char*>(&id), sizeof(uint64_t));
				out.write(reinterpret_cast<const char*>(data.data()), data.size() * sizeof(std::byte));
			}
		}
	}

	Scene SceneSerializer::DeserializeScene(std::vector<std::byte>&& blob)
	{
		// capture blob
		std::vector<std::byte> data(blob);

		// retrieve the header
		SceneHeader header = {};
		//header.id = data.

		return Scene();
	}
}