#include "SceneSerializer.h"
#include <filesystem>
#include <fstream>
#include <iostream>

namespace Defenestrate
{

	std::vector<std::byte> SceneSerializer::SerializeScene(Scene* scene, const std::string& name)
	{
		// create scene header
		SceneHeader head = {};
		strncpy(head.sceneName, name.c_str(), sizeof(head.sceneName)-1); // copy scene name into header
		head.numBehaviours = scene->tub.Size();

		// create behaviour defs and bucket entities
		std::vector<BehaviourDef> bDefs;
		bDefs.reserve(head.numBehaviours);
		entityAndBehaviours.clear();
		for (auto& [type, bucket] : scene->tub)
		{
			// create behaviour def
			BehaviourDef def = {};
			strncpy(def.name, type.name(), sizeof(def.name) - 1); // copy name in
			def.internalID = behaviourHasher(type.name());

			auto it = bSers.find(type);
			DFS_ASSERT_MSG(it != bSers.end(), "Tried to serialise a behaviour with no registered serialiser");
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
			strncpy(def.name, scene->GetName(entity).c_str(), MAX_ENTITY_NAME_LENGTH);
			def.id = entity.id;

			// for each behaviour serialize it and add it to this entity
			for (auto& [id, behaviour] : behaviours)
			{
				auto it = bSers.find(id);
				DFS_ASSERT_MSG(it != bSers.end(), "Tried to serialise a behaviour with no registered serialiser");
				auto data = it->second(behaviour);

				def.mySize += (data.size() * sizeof(std::byte)) + sizeof(uint64_t) + sizeof(uint32_t);
				
				def.behaviourIDSizeData.push_back({
					behaviourHasher(id.name()), // behaviour id
					data.size(),
					std::move(data) // data
					});

			}
			eDefs.emplace_back(std::move(def));
		}

		head.numEntities = eDefs.size();

		// write all this to a file
		std::filesystem::path p = "SceneOutput_COPY_TO_RESOURCES/" + name + ".scene";
		if (!std::filesystem::exists(p.parent_path())) // make sure the folder exists to avoid crashon
		{
			std::filesystem::create_directory(p.parent_path());
		}
		std::ofstream out(p, std::ios::binary);
		DFS_ASSERT_MSG(out.is_open(), "Failed to open scene file");
		
		// write header
		out.write(reinterpret_cast<const char*>(&head.id), sizeof(char) * 6);
		out.write(reinterpret_cast<const char*>(&head.sceneName), sizeof(char) * 63);
		out.write(reinterpret_cast<const char*>(&head.numBehaviours), sizeof(uint32_t));
		out.write(reinterpret_cast<const char*>(&head.numEntities), sizeof(uint32_t));

		// write each behaviour def
		for (auto& def : bDefs)
		{
			out.write(reinterpret_cast<const char*>(&def.name), sizeof(char)*63);
			out.write(reinterpret_cast<const char*>(&def.internalID), sizeof(uint64_t));
		}

		// write out each entity
		for (auto& def : eDefs)
		{
			// write size
			out.write(reinterpret_cast<const char*>(&def.mySize), sizeof(EntityDef::mySize));
			out.write(reinterpret_cast<const char*>(&def.id), sizeof(uint64_t));
			out.write(def.name, sizeof(char) * MAX_ENTITY_NAME_LENGTH);

			for (auto& [id, size, data] : def.behaviourIDSizeData)
			{
				out.write(reinterpret_cast<const char*>(&id), sizeof(uint64_t));
				out.write(reinterpret_cast<const char*>(&size), sizeof(uint32_t));
				out.write(reinterpret_cast<const char*>(data.data()), data.size() * sizeof(std::byte));
			}
		}
		out.close();

		// read in the file to return
		std::ifstream fstream("SceneOutput_COPY_TO_RESOURCES/" + name + ".scene", std::ios::binary | std::ios::ate);
		DFS_ASSERT_MSG(fstream.is_open(), "Failed to open scene file");

		// read data directly from file into data buffer
		std::vector<std::byte> blob;
		blob.resize(fstream.tellg());

		fstream.seekg(0);
		fstream.read(reinterpret_cast<char*>(blob.data()), blob.size());

		fstream.close();

		return blob;
	}

	void SceneSerializer::DeserializeScene(std::vector<std::byte>&& blob, Scene* scene)
	{
		// make sure this scene is empty
		scene->clear();

		// capture blob
		// create using this string constructor because the blob is full of null terminators
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		DFS_ASSERT(!data.fail());

		// retrieve the header
		SceneHeader header = {};
		data.read(reinterpret_cast<char*>(&header.id), sizeof(char)*6);
		data.read(reinterpret_cast<char*>(&header.sceneName), sizeof(char)*63);
		data.read(reinterpret_cast<char*>(&header.numBehaviours), sizeof(uint32_t));
		data.read(reinterpret_cast<char*>(&header.numEntities), sizeof(uint32_t));

		DFS_ASSERT_MSG(strncmp(header.id, "SCENE", 6) == 0, "The provided data was not a scene!");

		// retrieve behaviours
		std::vector<BehaviourDef> bDefs;
		bDefs.resize(header.numBehaviours);
		for (auto& d : bDefs)
		{
			data.read(reinterpret_cast<char*>(&d.name), sizeof(char)*63);
			data.read(reinterpret_cast<char*>(&d.internalID), sizeof(uint64_t));
		}

		// retrieve entities
		std::vector<EntityDef> eDefs;
		eDefs.resize(header.numEntities);
		
		for (size_t i = 0; i < eDefs.size(); i++)
		{
			data.read(reinterpret_cast<char*>(&eDefs[i].mySize), sizeof(uint32_t));
			data.read(reinterpret_cast<char*>(&eDefs[i].id), sizeof(uint64_t));
			data.read(eDefs[i].name, sizeof(char) * MAX_ENTITY_NAME_LENGTH);

			// retreive behaviour data
			int64_t size = eDefs[i].mySize;
			while (size > 0)
			{
				eDefs[i].behaviourIDSizeData.push_back({});
				auto& [id, readSize, bData] = eDefs[i].behaviourIDSizeData.back();

				data.read(reinterpret_cast<char*>(&id), sizeof(uint64_t));
				data.read(reinterpret_cast<char*>(&readSize), sizeof(uint32_t));

				bData.resize(readSize);
				data.read(reinterpret_cast<char*>(bData.data()), readSize);

				size -= readSize * sizeof(std::byte);
				size -= sizeof(uint64_t);
				size -= sizeof(uint32_t);
			}
		}
		
		// create entities
		for (auto& eDef : eDefs)
		{
			auto [entity, empty] = scene->SpawnEntity(eDef.name, eDef.id);

			for (auto& [id, size, data] : eDef.behaviourIDSizeData)
			{
				auto it = bDeSers.find(id);
				if (it == bDeSers.end())
				{
					DFS_ERROR("Scene tried to deserialize a behaviour without a registered deserializer!");
					continue;
				}
				it->second(entity, std::move(data), scene);
			}
		}

		BehaviorBase::scene = scene;
		scene->OnLoad();
	}
}