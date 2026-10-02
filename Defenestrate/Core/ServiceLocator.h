#include <Defenestrate/macros.h>

class ServiceLocator
{
private:
	ServiceLocator() {}; // only the server can make itself
	DISABLE_COPY_MOVE(ServiceLocator);

	ServiceLocator& Singleton() // only the server can get itself
	{
		static std::unique_ptr<ServiceLocator> singleton(new ServiceLocator());
		return *singleton;
	}

public:

	template <typename T> void Register(std::shared_ptr<T> system)
	template <typename T> T Get()
};