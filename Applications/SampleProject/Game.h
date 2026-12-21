#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>
#include "Behaviours/Rendered.h"
#include "Behaviours/DummyBehaviour.h"
#include "Behaviours/BallSpawner.h"
#include "Behaviours/IntroSplasher.h"
#include "Behaviours/Tag.h"
#include "Behaviours/Asteroid.h"
#include "Behaviours/Player.h"
#include "Behaviours/AsteroidMan.h"
#include "Behaviours/Bullet.h"


class Game : public Defenestrate::App
{
public:
	Game(const Defenestrate::EngineConfig& conf);
	~Game() = default;

protected:
	virtual void StartApp() override;
	virtual void CloseApp() override;
	virtual void OnTick(const float& dt) override;
	virtual void OnWindowMoved() override;
	virtual void OnPhysicsTick(const float& ft) override;
	virtual void OnRender() override;
	virtual void OnDrawUI() override;

	template<class... T>
	void RegisterBehaviours();

	void CreateRenderer();

	void StartFrame();
	void ClearRender();
	void DrawScene();
	void EndFrame();
private:
	// Renderer Instance Data Buffer
	Defenestrate::UniformBufferRef instanceDataBuffer;
	uint32_t instanceBufferSize = 1024 *8;
	uint32_t maxInstances = instanceBufferSize / sizeof(InstanceData);
	uint32_t instanceCount = 0;

	// Renderer Frame Data Buffer
	Defenestrate::UniformBufferRef frameDataBuffer;
	FrameData frameData;
	uint32_t frameDataBufferSize = 0;

	// Renderer Pipeline State
	Defenestrate::PipelineStateRef pipelineState;
	
	// Frame buffer the scene is rendered to
	Defenestrate::FrameBufferRef sceneTarget;

	// Keep hold of all the textures we load
	std::vector<Defenestrate::ResourceHandle> textureHandles;

	// Engine subsystems
	std::shared_ptr<Defenestrate::Platform> platform;
	std::shared_ptr<Defenestrate::PhysicsSystem> physics;

	Defenestrate::Editor editor;
};
