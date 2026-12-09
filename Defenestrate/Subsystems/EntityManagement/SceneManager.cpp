#include "SceneManager.h"
#include "BehaviourBase.h"
#include <Defenestrate/Core/Core.h>
#include <Defenestrate/Subsystems/ResourceManager/ResourceManager.h>

namespace Defenestrate
{
	void SceneManager::Init()
	{
		DFS_INFO("Initialising Scene Manager...");

		allPaths = std::vector<std::string>(std::move(RESOURCE_MAN->GetVFS()->GetItemsOfTypeInSubdir("Scenes/", ".scene")));

		DFS_INFO("Scene Manager Initialised succesfully!");
	}

	void SceneManager::Shutdown()
	{
		DFS_INFO("Scene Manager shutting down...");
		serializer.reset();
		DFS_INFO("Success!");
	}

	void SceneManager::RunScheduledLists()
	{
		if (sceneToLoad != "")
		{
			serializer->DeserializeScene(RESOURCE_MAN->GetVFS()->ReadFile(sceneToLoad), BehaviorBase::scene);

			curentScenePath = sceneToLoad;
			sceneToLoad = "";

		}
	}

	void SceneManager::LoadScene(const std::string& scenePath)
	{
		if (sceneToLoad != "")
		{
			DFS_ERROR("Called load scene multiple times this frame. Load Scene will always prioritise the first call.");
			return;
		}

		sceneToLoad = scenePath;
	}
	void SceneManager::LoadSceneImmediate(const std::string& scenePath)
	{
		sceneToLoad = scenePath;
		RunScheduledLists();
	}
	const std::vector<std::string>& SceneManager::GetAllScenePaths()
	{
		return allPaths;
	}
}