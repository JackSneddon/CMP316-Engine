#pragma once
#include "Defenestrate/types.h"

namespace Defenestrate
{
	class UniformBuffer
	{
		using UniformBufferRef = std::shared_ptr<UniformBuffer>;
	public:
		virtual ~UniformBuffer() = default;
		virtual void SetData(const void* data, const uint32_t& size, const uint32_t& offset = 0) = 0;
		
		static UniformBufferRef CreateUBuffer(const uint32_t& size, const uint32_t& binding);
	};
	using UniformBufferRef = std::shared_ptr<UniformBuffer>;
}