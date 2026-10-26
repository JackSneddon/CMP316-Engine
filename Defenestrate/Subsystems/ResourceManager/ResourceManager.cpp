#include "ResourceManager.h"

namespace Defenestrate
{
	void ResourceManager::Init()
	{
		DFS_INFO("Resource Manager initialising, beginning to register sub-managers...");
	}

	void ResourceManager::ShutDown()
	{
		DFS_INFO("Resource Manager shutting down, beginning to shutdown sub-managers...");

		for (auto& sub : subManagers)
		{
			sub.second->ShutDown();
		}
	}

	void ResourceManager::MountSHARD(const std::string& SHARDPath)
	{
		if (!vfs) vfs = std::make_shared<VirtualFileSystem>();
		vfs->Mount(std::make_unique<SHARDFileSystem>(SHARDPath));
	}
}