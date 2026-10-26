#pragma once
#include<memory>
namespace Defenestrate
{
	class App;
	class Core;
	App* MakeApp(int argc, char** argv);
	Core* MakeCore(App* app);
	namespace SHARD { int CreateShard(char* dir, bool useCompression); }
}

int main(int argc, char** argv)
{
	// check if these are shard packing args
	int a = 0;
	bool makeShard = false;
	bool compressShard = false;
	char* dir = nullptr;
	while (argc > 1 && a < argc)
	{
		if (strcmp(argv[a], "-SHARD"))
		{
			makeShard = true;
			a++;
			if (strcmp(argv[a], "-c"))
			{
				compressShard = true;
			}
			else {
				dir = argv[a];
				break;
			}

			a+=2;
			dir = argv[a];
			break;
		}
		a++;
	}
	if (compressShard) return Defenestrate::SHARD::CreateShard(dir, compressShard);


	// kickstart the engine
	std::unique_ptr<Defenestrate::Core> core(Defenestrate::MakeCore(Defenestrate::MakeApp(argc, argv)));

	return core->Run();
}