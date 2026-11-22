#pragma once
#include <Defenestrate/Subsystems/Physics/PhysicsSystem.h>

namespace Defenestrate
{
	class PhysicsSystem_B2D : public PhysicsSystem
	{
	public:
		PhysicsSystem_B2D();
		virtual ~PhysicsSystem_B2D();
		DISABLE_COPY_MOVE(PhysicsSystem_B2D)
	public:

		virtual void Init(const EngineConfig& conf) final override;
		virtual void ShutDown() final override;

		virtual void Step(const float& step);

	protected:
		struct Impl;
		std::unique_ptr<Impl> impl;

		EngineConfig cfg;
	};
}