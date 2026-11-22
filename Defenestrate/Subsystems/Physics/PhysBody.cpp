#include "PhysBody.h"
#include "B2DImpl/PhysBody_B2D.h"
#include "PhysicsSystem.h"


namespace Defenestrate
{
	OwnedPhysBody PhysBody::MakeBody(const PhysBodyDescription& desc)
	{
		switch (PhysicsSystem::GetAPI())
		{
		case PhysicsSystem::API::Box2D:
			return std::make_unique<PhysBody_B2D>(desc);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a physics body with an unsuported API!");
			return nullptr;
			break;
		}
	}
}