#pragma once
#include "Scene.h"

namespace Defenestrate
{
	class Editor
	{
	public:
		Editor() = default;
		~Editor() = default;

	public:

		void DrawEditorUI();

	private:
		std::map<size_t, std::vector<std::pair<std::type_index, BehaviorBase*>>> inspectorGroups;
	};
}