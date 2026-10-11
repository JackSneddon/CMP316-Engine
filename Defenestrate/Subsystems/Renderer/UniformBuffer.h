#pragma once
#include "Defenestrate/types.h"
#include "Defenestrate/common.h"

namespace Defenestrate
{
	class UniformBuffer
	{
		using UniformBufferRef = std::shared_ptr<UniformBuffer>;
	public:
		virtual ~UniformBuffer() = default;
		virtual void SetData(const void* data, const uint32_t& size, const uint32_t& offset = 0) = 0;
		virtual void SetData(const uint32_t& size, const uint32_t& offset, std::function<void(void*)> writer) = 0;

		virtual void Bind() = 0;
		virtual void Unbind() = 0;
		
		static UniformBufferRef CreateUBuffer(const uint32_t& size, const uint32_t& binding);
	};
	using UniformBufferRef = std::shared_ptr<UniformBuffer>;
}