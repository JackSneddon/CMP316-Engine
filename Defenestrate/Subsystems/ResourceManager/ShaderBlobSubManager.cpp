#include "ShaderBlobSubManager.h"

namespace Defenestrate
{
	ResourceHandle ShaderBlobSubManager::Load(const std::string& name, const std::string& filepath)
	{
		ResourceHandle handle = MakeHandle(name);
		if (registry.contains(handle)) return handle;

		handleNames[handle] = name;

		// load and store blob from memory
		registry[handle] = { vfs->ReadFile(filepath) };
		DFS_INFO("Loaded shader blob '%s' from '%s' with handle '%i'", name.c_str(), filepath.c_str(), handle);
		return handle;
	}

	void* ShaderBlobSubManager::Get(ResourceHandle handle)
	{
		auto it = registry.find(handle);
		if (it == registry.end())
		{
			DFS_ERROR("Requested shader blob could not be found from the handle (%i) provided! Did you provide the wrong one?", handle);
			return nullptr;
		}

		//TODO: change resource manager to return shared ptrs
		return &it->second;
	}

	void ShaderBlobSubManager::Init(std::shared_ptr<VirtualFileSystem> _vfs)
	{
		DFS_INFO("Initialising shader blob manager...");
		vfs = _vfs;
		DFS_INFO("Success!");
	}

	void ShaderBlobSubManager::ShutDown()
	{
		DFS_INFO("Shutting down shader blob manager...");
		registry.clear();
		DFS_INFO("Success!");
	}
}