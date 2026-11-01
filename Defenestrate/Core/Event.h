#pragma once
#include <functional>
#include <concepts>
#include <utility>
#include <vector>
#include "Logger.h"

template<typename F, typename... Args>
concept Function = requires(F f, Args... args) { { f(std::forward(args)...) }; };

namespace Defenestrate
{
	template<typename... Args>
	class Event
	{
		using Callback = std::function<void(Args...)>;
	public:
		Event() = default;
		~Event() = default;

	public:
		
		void operator += (Callback& f) { Subscribe(f); };
		void operator -= (Callback& f) { Unsubscribe(f); };
		void operator()(Args... args)
		{
			for (auto& cb : callbacks)
			{
				cb(std::forward<Args>(args)...);
			}
		}

		void Subscribe(Callback c)
		{
			callbacks.push_back(c);
		}

		void Unsubscribe(Callback c)
		{
			auto it = callbacks.begin();
			for (size_t i = 0; i < callbacks.size(); i++)
			{
				it = it + i;
				if (FnAreEqual(*it, c)) break;
			}

			//if (it == callbacks.back()) DFS_ERROR("Attempted to remove a callback from an event that doesn't contain it!"); return;

			callbacks.erase(it);
		}
		
	private:
		inline bool FnAreEqual(Callback& a, Callback& b) const
		{
			typedef void(fnType)(Args...);
			fnType** fnPtrA = a.template target<fnType*>();
			fnType** fnPtrB = b.template target<fnType*>();

			return (size_t)*fnPtrA == (size_t)*fnPtrB;
		}
	private:
		std::vector<Callback> callbacks;
	};
}