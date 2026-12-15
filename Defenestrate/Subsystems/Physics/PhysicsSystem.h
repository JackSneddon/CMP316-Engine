#pragma once
#include "Defenestrate/macros.h"
#include "Defenestrate/types.h"
#include "Defenestrate/common.h"
#define DFS_PHYSICS Defenestrate::Core::serviceLocator.Get<Defenestrate::PhysicsSystem>()
namespace Defenestrate
{
	class PhysicsSystem
	{
	public:
		enum class API
		{
			None = 0,
			Box2D = 1,
		};

	public:
		virtual ~PhysicsSystem() = default;

		virtual void Init(const EngineConfig& conf) = 0;
		virtual void ShutDown() = 0;

		virtual void Reset() = 0;
		virtual void Step(const float& step) = 0;

	public:
		static void SetAPI(const API& chosen);
		static API GetAPI() { return api; };
		static std::shared_ptr<PhysicsSystem> Create();

		static float GetTimestep() { return timeStep; };
	protected:
		static inline float timeStep = 0.f;
		static bool apiSet;
		static API api;
	};
}