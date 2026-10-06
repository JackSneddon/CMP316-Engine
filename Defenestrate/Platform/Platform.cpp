#include "Platform.h"
#include "PlatformWindows.h"

namespace Defenestrate
{
	Platform::OS Platform::os = Platform::OS::None;

	Platform::OS Platform::GetOS()
	{
		return os;
	}

	void Platform::SetOS(OS o)
	{
		Platform::os = o;
	}

	std::shared_ptr<Platform> Platform::CreatePlatform()
	{
		switch (Platform::GetOS())
		{
		case Platform::OS::Windows:
			DFS_INFO("Platform: Windows")
			return std::make_shared<PlatformWindows>();
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a platform that isn't implemented yet!");
			return nullptr;
			break;
		}
	}
}