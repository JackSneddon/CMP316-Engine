#include "PhysicsSystem.h"
#include "B2DImpl/PhysicsSystem_B2D.h"

namespace Defenestrate
{
	PhysicsSystem::API PhysicsSystem::api = PhysicsSystem::API::None;
	bool PhysicsSystem::apiSet = false;


	void PhysicsSystem::SetAPI(const API& chosen)
	{
		DFS_ASSERT_MSG(!apiSet, "You cannot change the physics api after it has been chosen!");
		apiSet = true;
		api = chosen;
	}

	std::shared_ptr<PhysicsSystem> PhysicsSystem::Create()
	{
		switch (api)
		{
		case API::Box2D:
			DFS_INFO("Physics Backend: Box2D");
			return std::make_shared<PhysicsSystem_B2D>();
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a physics backend with an unsuported API!");
			return nullptr;
			break;
		}
	}

}