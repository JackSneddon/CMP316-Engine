#pragma once
#include <Defenestrate/Defenestrate.h>

class Game : public Defenestrate::App
{
public:
	Game(const Defenestrate::EngineConfig& conf);
	~Game() = default;

protected:
	virtual void StartApp() override;
	virtual void CloseApp() override;
	virtual void OnTick(const float& dt) override;
	virtual void OnPhysicsTick(const float& ft) override;
	virtual void OnRender() override;
	virtual void OnDrawUI() override;

private:
	void CreateInstances();

private:
	std::vector<std::shared_ptr<Defenestrate::SwapChain>> swapChains;
	std::shared_ptr<Defenestrate::FrameBuffer> sceneTarget;
	Defenestrate::UniformBufferRef instanceDataBuffer;
	Defenestrate::Bucket<InstanceData> instances;
	std::vector<Defenestrate::BucketHandle> instanceHandles;
	//Defenestrate::Pool<InstanceData> instances;
	//std::vector<InstanceData> instances;
	uint32_t instanceBufferSize = 1024;// *8;
	uint32_t maxInstances = instanceBufferSize / sizeof(InstanceData);
	uint32_t instanceCount = 0;
	Defenestrate::PipelineStateRef pipelineState;
	Defenestrate::UniformBufferRef frameDataBuffer;
	uint32_t frameDataBufferSize = 0;
	FrameData frameData;
	
	std::vector<Defenestrate::ResourceHandle> textureHandles;
};
