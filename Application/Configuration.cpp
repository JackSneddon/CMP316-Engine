#include "Application/Game.h"
#include "Defenestrate/main.h"

// -=-=-=-=-=-=-=- ENGINE/APP CONFIGURATION -=-=-=-=-=-=-=-

Defenestrate::App* Defenestrate::MakeApp(int argc, char** argv)
{
	Defenestrate::EngineConfig conf;
	conf.dummy = 8; // thats my favourite number :)

	return new Game(conf);
}

// -=-=-=-=-=-=-=- ENGINE INITIALISATION DO NOT TOUCH -=-=-=-=-=-=-=-

Defenestrate::Core* Defenestrate::MakeCore(App* app)
{
	return new Core(app);
}