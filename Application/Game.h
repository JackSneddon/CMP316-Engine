#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>
#include "Behaviours/Rendered.h"
#include "Behaviours/Moveable.h"
#include "Behaviours/Elevator.h"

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

private:
	void CreateInstances();

private:
	Defenestrate::Scene scene;

	Defenestrate::UniformBufferRef instanceDataBuffer;
	uint32_t instanceBufferSize = 1024 *8;
	uint32_t maxInstances = instanceBufferSize / sizeof(InstanceData);
	uint32_t instanceCount = 0;

	Defenestrate::PipelineStateRef pipelineState;
	Defenestrate::UniformBufferRef frameDataBuffer;

	uint32_t frameDataBufferSize = 0;
	
	std::vector<std::shared_ptr<Defenestrate::SwapChain>> swapChains;
	std::shared_ptr<Defenestrate::FrameBuffer> sceneTarget;

	std::vector<Defenestrate::ResourceHandle> textureHandles;

	Defenestrate::Editor editor;
	Defenestrate::SceneSerializer serializer;

	std::shared_ptr<Defenestrate::Platform> platform;
	std::shared_ptr<Defenestrate::PhysicsSystem> physics;
};
