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

private:
	std::vector<std::shared_ptr<Defenestrate::SwapChain>> swapChains;
	std::shared_ptr<Defenestrate::FrameBuffer> sceneTarget;
	Defenestrate::VertexBufferRef vBuff;
	Defenestrate::IndexBufferRef iBuff;
	Defenestrate::IndexBufferRef iBuff2;
};
