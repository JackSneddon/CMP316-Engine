#include "TextureSubManager.h"
#include "Defenestrate/Platform/Platform.h"
#include "Defenestrate/Subsystems/Implementations/ResourceManager/TextureSubManager_Windows.h"

namespace Defenestrate
{
	std::shared_ptr<TextureSubManager> TextureSubManager::CreateManager()
	{
		switch (Platform::GetOS())
		{
		case Platform::OS::Windows:
			return std::make_shared<TextureSubManager_Windows>();
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a texture sub manager that isn't implemented yet!");
			return nullptr;
			break;
		}
	}
}