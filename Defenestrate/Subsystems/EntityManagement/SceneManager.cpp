#include "SceneManager.h"
#include "BehaviourBase.h"
#include <Defenestrate/Core/Core.h>
#include <Defenestrate/Subsystems/ResourceManager/ResourceManager.h>

namespace Defenestrate
{
	void SceneManager::Init()
	{
		DFS_INFO("Initialising Scene Manager...");

		allPaths = std::vector<std::string>(std::move(DFS_RESOURCE_MAN->GetVFS()->GetItemsOfTypeInSubdir("Scenes/", ".scene")));
		serializer = std::make_unique<SceneSerializer>();

		DFS_INFO("Scene Manager Initialised succesfully!");
	}

	void SceneManager::Shutdown()
	{
		DFS_INFO("Scene Manager shutting down...");
		scene.OnExit();
		scene.clear();
		serializer.reset();
		DFS_INFO("Success!");
	}

	void SceneManager::RunScheduledLists()
	{
		DFS_SCENE->RunScheduledLists();
		if (sceneToLoad != "")
		{
			scene.OnExit();
			DFS_INFO("Unloading scene '%s'", curentScenePath.c_str());
			serializer->DeserializeScene(DFS_RESOURCE_MAN->GetVFS()->ReadFile(sceneToLoad), &scene);

			curentScenePath = sceneToLoad;
			sceneToLoad = "";
			DFS_INFO("Loading scene '%s'", curentScenePath.c_str());

			scene.OnLoad();
			scene.OnStart();

			// discard the time accumulated by loading.
			DFS_PLATFORM->GetDeltaTime();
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