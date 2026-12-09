#pragma once
#include <Defenestrate/common.h>
#include <Defenestrate/types.h>
#include <Defenestrate/macros.h>
#include "Scene.h"
#include "SceneSerializer.h"

#define SCENE_MAN Defenestrate::Core::serviceLocator.Get<Defenestrate::SceneManager>()
#define SCENE Defenestrate::SceneManager::GetScene()

namespace Defenestrate
{
	class SceneManager
	{
		friend class Core;
		friend class Editor;
	public:
		SceneManager() = default;
		~SceneManager() = default;
		
	private:
		void Init();
		void Shutdown();

		void RunScheduledLists();
	public:
		/// <summary>
		/// Loads a scene at the beginning of the next frame.
		/// Must be in the format "Scenes/scenepath_subdir/sceneName.scene"
		/// </summary>
		/// <param name="scenePath">Path to the scene.</param>
		void LoadScene(const std::string& scenePath);
		/// <summary>
		/// Loads a scene IMMEDIATELY.
		/// Overrides the regular Load Scene rules.
		/// Must be in the format "Scenes/scenepath_subdir/sceneName.scene"
		/// </summary>
		/// <param name="scenePath">Path to the scene.</param>
		void LoadSceneImmediate(const std::string& scenePath);
		/// <summary>
		/// Gets the path of the current scene;
		/// In the format "Scenes/scenepath_subdir/sceneName.scene"
		/// </summary>
		/// <returns>Scene path</returns>
		std::string GetCurrentScenePath() { return curentScenePath; };
		/// <summary>
		/// Gets every scene filepath found in Scenes/*
		/// In the format "Scenes/scenepath_subdir/sceneName.scene"
		/// </summary>
		/// <returns>Vector of scene paths.</returns>
		const std::vector<std::string>& GetAllScenePaths();

		static Scene* GetScene()
		{
			return &scene;
		}

	private:
		static Scene scene;

		std::string curentScenePath = "";
		std::string sceneToLoad = "";
		std::vector<std::string> allPaths;

		std::shared_ptr<SceneSerializer> serializer = nullptr;
	};
}