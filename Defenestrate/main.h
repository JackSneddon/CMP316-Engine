#pragma once
#include <memory>
#include <string_view>
#include <cstdio>

#ifndef DEBUG
#ifdef WIN32
#pragma comment(linker, "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup")
#endif // WIN32
#endif // DEBUG


namespace Defenestrate
{
	class App;
	class Core;
	App* MakeApp(int argc, char** argv, bool isEditor);
	Core* MakeCore(App* app);
	namespace SHARD { int CreateShard(char* dir, bool useCompression); }
	namespace PreProcessor { void CompileShaders(const std::string& shadersDir, const std::string& entrypoint, const std::string& languageTarget); }
}

struct Options
{
	bool makeShard = false;
	bool compressShard = false;
	char* shardDir = nullptr;

	bool compileShaders = false;
	char* shadersDir = nullptr;
	char* shaderEntrypoint = nullptr;
	char* shaderTarget = nullptr;

	bool openAsEditor = false;
};

static bool ParseArgs(int argc, char** argv, Options& opts)
{
	for (int i = 1; i < argc; ++i) // skip argv[0]
	{
		const std::string_view arg = argv[i];

		if (arg == "-SHARD")
		{
			opts.makeShard = true;
			if (i + 1 < argc && std::string_view(argv[i + 1]) == "-c")
			{
				opts.compressShard = true;
				++i;
			}
			if (i + 1 >= argc)
			{
				std::fprintf(stderr, "-SHARD requires a directory\n");
				return false;
			}
			opts.shardDir = argv[++i];
		}
		else if (arg == "-COMPILE_SHADERS")
		{
			if (i + 3 >= argc)
			{
				std::fprintf(stderr, "-COMPILE_SHADERS requires <dir> <entry> <target>\n");
				return false;
			}
			opts.compileShaders = true;
			opts.shadersDir = argv[++i];
			opts.shaderEntrypoint = argv[++i];
			opts.shaderTarget = argv[++i];
		}
		else if (arg == "-EDITOR")
		{
			opts.openAsEditor = true;
		}
		else
		{
			std::fprintf(stderr, "Unknown argument: %s\n", argv[i]);
			return false;
		}
	}
	return true;
}


int main(int argc, char** argv)
{
	// check if these are shard packing args
	Options opts;
	if (!ParseArgs(argc, argv, opts)) return 1;

	if (opts.compileShaders) Defenestrate::PreProcessor::CompileShaders(opts.shadersDir, opts.shaderEntrypoint, opts.shaderTarget);

	if (opts.makeShard) // only return if not opening the editor
	{
		if (!opts.openAsEditor) return Defenestrate::SHARD::CreateShard(opts.shardDir, opts.compressShard);
		else Defenestrate::SHARD::CreateShard(opts.shardDir, opts.compressShard);
	}

	// kickstart the engine
	std::unique_ptr<Defenestrate::Core> core(Defenestrate::MakeCore(Defenestrate::MakeApp(argc, argv, opts.openAsEditor)));

	return core->Run();
}