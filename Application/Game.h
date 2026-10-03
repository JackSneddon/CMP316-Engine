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
	virtual void OnTick() override;
	virtual void OnPhysicsTick() override;
	virtual void OnRender() override;
};
