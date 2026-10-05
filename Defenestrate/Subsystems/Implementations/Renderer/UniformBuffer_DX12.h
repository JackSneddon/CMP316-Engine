#pragma once
#include "Defenestrate/Subsystems/Renderer/UniformBuffer.h"

namespace Defenestrate
{
	class UniformBuffer_DX12 final : public UniformBuffer
	{
	public:
		UniformBuffer_DX12(const uint32_t& size, const uint32_t& binding);
	};
}