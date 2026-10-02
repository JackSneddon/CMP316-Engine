#include "ServiceLocator.h"

namespace Defenestrate
{
	template<typename T>
	std::shared_ptr<T> ServiceLocator::Register()
	{
		instance().services[typeid(T).hash_code] = std::make_shared<T>(new T());
	}

	template<typename T>
	std::shared_ptr<T> ServiceLocator::Get()
	{
		return instance().services.find(typeid(T).hash_code);
	}
}