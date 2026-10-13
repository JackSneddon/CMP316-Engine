#pragma once
#include "Defenestrate/Subsystems/Renderer/Pipeline.h"

namespace Defenestrate
{
	class ShaderInputLayout_DX12 final : public ShaderInputLayout
	{
	public:
		ShaderInputLayout_DX12(InputLayoutDescription&& layout);
		virtual ~ShaderInputLayout_DX12();

	private:
	};

	class PipelineState_DX12 final : public PipelineState
	{
	public:
		PipelineState_DX12(PipelineDescription&& desc, ShaderInputLayoutRef inputLayout);
		virtual ~PipelineState_DX12();
	private:
	};
}