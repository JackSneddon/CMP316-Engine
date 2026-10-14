#pragma once
#include "Defenestrate/Subsystems/Renderer/Pipeline.h"
#include <d3d12.h>
#include <dxgi1_6.h>
#include <dxcapi.h>

namespace Defenestrate
{
	class ShaderInputLayout_DX12 final : public ShaderInputLayout
	{
		friend class PipelineState_DX12;
	public:
		ShaderInputLayout_DX12() = default;
		ShaderInputLayout_DX12(InputLayoutDescription& layout);
		virtual ~ShaderInputLayout_DX12();

	private:
		ID3D12RootSignature* rootSig = nullptr;
		std::vector<D3D12_ROOT_PARAMETER> rootParams;
		std::vector<D3D12_STATIC_SAMPLER_DESC> staticSamplers;

	};

	class PipelineState_DX12 final : public PipelineState
	{
	public:
		PipelineState_DX12() = default;
		PipelineState_DX12(PipelineDescription& desc, ShaderInputLayoutRef inputLayout);
		virtual ~PipelineState_DX12();

		virtual void Bind() final override;
		virtual void UnBind() final override;
	private:
		ID3D12PipelineState* pipelineState = nullptr;
		std::shared_ptr<ShaderInputLayout_DX12> shaderInputLayout;

		IDxcBlob* CompileShader(const std::wstring& path, const std::wstring& entry, const std::wstring& target);
	};
}
