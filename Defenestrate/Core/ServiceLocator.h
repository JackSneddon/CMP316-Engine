//#include "Defenestrate/macros.h"
#include <map>
#include <typeinfo>
#include <memory>

class ServiceLocator
{
private:
	ServiceLocator() {}; // only the server can make itself
	//DISABLE_COPY_MOVE(ServiceLocator);

	ServiceLocator& Singleton() // only the server can get itself
	{
		static std::unique_ptr<ServiceLocator> singleton(new ServiceLocator());
		return *singleton;
	}
public:

	template <typename T>
	static void Register(std::shared_ptr<T> system);
	template <typename T>
	static T Get();

private:
	std::map<size_t, void*> services;
};