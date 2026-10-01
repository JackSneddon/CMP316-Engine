#include "SystemServer.h"

template<typename T>
void SystemServer::Register(std::share_ptr<T> system)
{

}

template<typename T>
T Get()
{
	return T();
}