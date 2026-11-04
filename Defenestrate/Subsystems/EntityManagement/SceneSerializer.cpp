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
		strncpy(head.sceneName, name.c_str(), std::min(name.size(), (size_t)63)); // copy scene name into header
		head.numBehaviours = scene->tub.Size();

		// create behaviour defs and bucket entities
		std::vector<BehaviourDef> bDefs;
		std::map<Entity, std::vector<std::pair<std::type_index, BehaviorBase*>>, EntityComparator> entityAndBehaviours;

		for (auto& [type, bucket] : scene->tub)
		{
			// create behaviour def
			BehaviourDef def = {};
			strncpy(def.name, type.name(), std::min(name.size(), (size_t)63)); // copy name in
			def.internalID = type.hash_code();
			//def.sizeOfData = bSers[type].first;


			// bucket entities
			std::function<void(BehaviorBase*)> collector = [entityAndBehaviours, type](BehaviorBase* b) {
				entityAndBehaviours[b->entity].push_back(std::make_pair(type, b));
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
				auto data = bSers[id](behaviour);
				def.mySize += data.size() + sizeof(size_t);

				def.behavioursToData.push_back(std::make_pair(
					data.size(), // size of the data
					std::move(data) // 
				));
			}
		}


		// write all this to a file
		std::ofstream out("Resources/Scenes/" + name + ".scene", std::ios::binary);
		
		// write header
		out.write(reinterpret_cast<const char*>(&head), sizeof(SceneHeader));

		// write each behaviour def
		for (auto& def : bDefs)
		{
			out.write(reinterpret_cast<const char*>(&def), sizeof(BehaviourDef));
		}

		// write out each entity
		for (auto& def : eDefs)
		{
			// write size
			out.write(reinterpret_cast<const char*>(&def.mySize), sizeof(EntityDef::mySize));

			// TODO: FINISH WORKING HERE JACK
			DFS_ASSERT_MSG(false "Jack start working here again");

		}
	}

	Scene SceneSerializer::DeserializeScene(std::vector<std::byte> blob)
	{
		return Scene();
	}
}