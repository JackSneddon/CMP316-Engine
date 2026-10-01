#include <Defenestrate/macros.h>

class SystemServer
{
private:
	SystemServer() {}; // only the server can make itself
	DISABLE_COPY_MOVE(SystemServer);

	SystemServer& Singleton() // only the server can get itself
	{
		static std::unique_ptr<SystemServer> singleton(new SystemServer());
		return *singleton;
	}

public:

	template <typename T> void Register(std::shared_ptr<T> system)
	template <typename T> T Get()
};