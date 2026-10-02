#pragma once
#include<memory>

namespace Defenestrate { class App; }

extern Defenestrate::App* Defenestrate::MakeApp(int argc, char** argv);

int main(int argc, char** argv)
{
	//TODO: make the platform here


	// create the application and run it
	std::unique_ptr<Defenestrate::App> app(Defenestrate::MakeApp(argc, argv));
	app->Run();
	return 0;
}