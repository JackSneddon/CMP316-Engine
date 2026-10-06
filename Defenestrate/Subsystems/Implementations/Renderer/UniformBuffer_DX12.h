#pragma once
#include "Defenestrate/Subsystems/Renderer/UniformBuffer.h"

namespace Defenestrate
{
	class UniformBuffer_DX12 final : public UniformBuffer
	{
	public:
		UniformBuffer_DX12(const uint32_t& size, const uint32_t& binding);
		virtual ~UniformBuffer_DX12();

		virtual void SetData(const void* data, const uint32_t& size, const uint32_t& offset = 0) final override;

	};
}