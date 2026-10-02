#include "ServiceLocator.h"

template<typename T>
void ServiceLocator::Register(std::share_ptr<T> system)
{

}

template<typename T>
T Get()
{
	return T();
}