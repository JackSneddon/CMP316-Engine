#include <Applications/SampleProject/Game.h>
#include "Defenestrate/main.h"

// -=-=-=-=-=-=-=- ENGINE/APP CONFIGURATION -=-=-=-=-=-=-=-

Defenestrate::App* Defenestrate::MakeApp(int argc, char** argv, bool isEditor)
{
	Defenestrate::EngineConfig conf;
	conf.isEditor = isEditor;

	conf.physicsTimestep = 1.0 / 50.0;
	conf.physicsSubSteps = 4;
	conf.physicsGravityDir = { 0.f, -9.8f };

	conf.showGUIWindow = false;
	conf.guiDesktopCoverPercent = 0.22f;
	conf.guiWindowAspect = 1.f; // square
	conf.SHARDFile = "Resources/Resources.SHARD";

	return new Game(conf);
}

// -=-=-=-=-=-=-=- ENGINE INITIALISATION DO NOT TOUCH -=-=-=-=-=-=-=-

Defenestrate::Core* Defenestrate::MakeCore(App* app)
{
	return new Core(app);
}

// this is required for shader compilation
#ifdef _WIN32
#include <windows.h>

extern "C"
{
	__declspec(dllexport) extern const UINT D3D12SDKVersion = 619;
	__declspec(dllexport) extern const char* D3D12SDKPath = ".\\D3D12\\";
}
#endif
