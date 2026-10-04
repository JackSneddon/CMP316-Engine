#pragma once
#include "Defenestrate/Defenestrate.h"
#include "Defenestrate/types.h"

class Game : public Defenestrate::App
{
public:
	Game(const Defenestrate::EngineConfig& conf);
	~Game() = default;

protected:
	virtual void CloseApp() override;
	virtual void OnTick(const float& dt) override;
	virtual void OnPhysicsTick(const float& ft) override;
	virtual void OnRender() override;
};
