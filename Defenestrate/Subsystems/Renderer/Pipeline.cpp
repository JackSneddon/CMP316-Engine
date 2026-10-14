#include "Pipeline.h"
#include "RendererBackend.h"
#include "Defenestrate/Subsystems/Implementations/Renderer/Pipeline_DX12.h"

namespace Defenestrate
{
	void InputLayoutDescription::AddRootConstant(uint32_t&& num32bitVals, uint32_t&& register_, uint32_t&& space)
	{
		inputs.emplace_back(
			ShaderElement::RootConstant,
			register_,
			space,
			num32bitVals
		);
	}
	void InputLayoutDescription::AddCBV(uint32_t&& register_, uint32_t&& space)
	{
		inputs.emplace_back(
			ShaderElement::ConstantBuffer,
			register_,
			space,
			0
		);
	}
	void InputLayoutDescription::AddSRV(uint32_t&& register_, uint32_t&& space)
	{
		inputs.emplace_back(
			ShaderElement::ShaderResource,
			register_,
			space,
			0
		);
	}
	void InputLayoutDescription::AddUAV(uint32_t&& register_, uint32_t&& space)
	{
		inputs.emplace_back(
			ShaderElement::UnorderedAccess,
			register_,
			space,
			0
		);
	}

	void InputLayoutDescription::AddStaticSampler(uint32_t&& register_, bool&& smoothSample, TextureAddressMode&& addressMode)
	{
		samplers.emplace_back(
			register_,
			addressMode,
			smoothSample
		);
	}



	ShaderInputLayoutRef ShaderInputLayout::MakeInputLayout(InputLayoutDescription& layout)
	{
		switch (RendererBackend::GetAPI())
		{
		case RendererBackend::API::DX12:
			return std::make_shared<ShaderInputLayout_DX12>(layout);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a shader input layout with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
	PipelineStateRef PipelineState::MakePipeline(PipelineDescription& desc, ShaderInputLayoutRef inputLayout)
	{
		switch (RendererBackend::GetAPI())
		{
		case RendererBackend::API::DX12:
			return std::make_shared<PipelineState_DX12>(desc, inputLayout);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a pipeline state with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
}