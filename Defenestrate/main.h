#pragma once
#include<memory>

namespace Defenestrate { class App; class Core; }

extern Defenestrate::App* Defenestrate::MakeApp(int argc, char** argv);
extern Defenestrate::Core* Defenestrate::MakeCore(Defenestrate::App* app);

int main(int argc, char** argv)
{
	// kickstart the engine
	std::unique_ptr<Defenestrate::Core> core(Defenestrate::MakeCore(Defenestrate::MakeApp(argc, argv)));
	core->Run();
	return 0;
}