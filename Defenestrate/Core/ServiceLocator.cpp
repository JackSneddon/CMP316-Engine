#include "ServiceLocator.h"

template<typename T>
void ServiceLocator::Register(std::shared_ptr<T> system)
{
	Singleton().services[typeid(T).hash_code]
}

template<typename T>
T ServiceLocator::Get()
{
	return Singleton().services.find(typeid(T).hash_code);
}