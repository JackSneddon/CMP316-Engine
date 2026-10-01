#include <Defenestrate.h>
#include "Defenestrate/main.h"

class Game : public Defenestrate::App
{
public:
	Game(const Defenestrate::EngineConfig& conf) : App(desc)
	{
		// do something special here :)
	}
};

Defenestrate::App* Defenestrate::MakeApp(int argc, char** argv)
{
	Defenestrate::EngineConfig conf;
	conf.dummy = 8; // thats my favourite number :)

	return new Game(conf);
}