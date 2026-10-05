#pragma once
#include "Defenestrate/types.h"

namespace Defenestrate
{
	class UniformBuffer
	{
	public:
		virtual ~UniformBuffer() = default;
		virtual void SetData(const void* data, const uint32_t& size, const uint32_t& offset = 0) = 0;
		
		static std::shared_ptr<UniformBuffer> CreateUBuffer(const uint32_t& size, const uint32_t& binding);
	};
}