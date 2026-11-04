#pragma once
#include "Scene.h"
#include <Defenestrate/common.h>

namespace Defenestrate
{
	class SceneSerializer
	{
		friend class Core;
		friend class Editor;
	public:
		SceneSerializer() = default;
		~SceneSerializer() = default;

	protected:

		void SerializeScene(Scene* scene);
		Scene DeserializeScene(const std::string& path);

	};
	
}