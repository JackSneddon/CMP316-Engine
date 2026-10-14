#include "Pipeline_DX12.h"
#include "GraphicsContext_DX12.h"
#include "Defenestrate/Subsystems/Renderer/RenderCommand.h"
#include <string.h>
#include <d3dcompiler.h>
#include "Texture_DX12.h"

namespace Defenestrate
{
    ShaderInputLayout_DX12::ShaderInputLayout_DX12(InputLayoutDescription& layout)
    {
        HRESULT hr;
        rootParams.reserve(layout.inputs.size());
        staticSamplers.reserve(layout.samplers.size());

        for (auto& input : layout.inputs)
        {
            D3D12_ROOT_PARAMETER param = {};
            param.ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;

            switch (input.elementType)
            {
            case ShaderElement::RootConstant:
                param.ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
                param.Constants.Num32BitValues = input.num32bitVals;
                param.Constants.ShaderRegister = input.register_;
                param.Constants.RegisterSpace = input.space;
                rootParams.emplace_back(param);

                continue;
            case ShaderElement::ConstantBuffer:
                param.ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
                break;
            case ShaderElement::ShaderResource:
                param.ParameterType = D3D12_ROOT_PARAMETER_TYPE_SRV;
                break;
            case ShaderElement::UnorderedAccess:
                param.ParameterType = D3D12_ROOT_PARAMETER_TYPE_UAV;
                break;
            case ShaderElement::Sampler:
                continue;
            }

            param.Descriptor.ShaderRegister = input.register_;
            param.Descriptor.RegisterSpace = input.space;
            rootParams.emplace_back(param);
        }

        for (auto& sampler : layout.samplers)
        {
            D3D12_STATIC_SAMPLER_DESC desc = {};
            desc.Filter = sampler.smoothSample ? D3D12_FILTER_MIN_MAG_MIP_LINEAR : D3D12_FILTER_MIN_MAG_MIP_POINT;
            desc.AddressU = desc.AddressV = desc.AddressW = (D3D12_TEXTURE_ADDRESS_MODE)sampler.addressMode;
            desc.MaxLOD = D3D12_FLOAT32_MAX;
            desc.ShaderRegister = sampler.register_;
            desc.ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

        }

        D3D12_ROOT_SIGNATURE_DESC desc = {};
        desc.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT | D3D12_ROOT_SIGNATURE_FLAG_CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED;

  
        desc.NumParameters = rootParams.size();
        desc.pParameters = rootParams.data();

        desc.NumStaticSamplers = staticSamplers.size();
        desc.pStaticSamplers = staticSamplers.data();

        ID3DBlob* signatureBlob = nullptr;
        ID3DBlob* errorBlob = nullptr;
        hr = D3D12SerializeRootSignature(&desc, D3D_ROOT_SIGNATURE_VERSION_1, &signatureBlob, &errorBlob);
        DFS_ASSERT(SUCCEEDED(hr));
        hr = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice().lock()->CreateRootSignature(0, signatureBlob->GetBufferPointer(), signatureBlob->GetBufferSize(), IID_PPV_ARGS(&rootSig));
        DFS_ASSERT(SUCCEEDED(hr));

        if (signatureBlob) { signatureBlob->Release(); signatureBlob = nullptr; };
        if (errorBlob) { errorBlob->Release(); errorBlob = nullptr; };
    }
    ShaderInputLayout_DX12::~ShaderInputLayout_DX12()
    {
        rootSig->Release(); rootSig = nullptr;
    }


    PipelineState_DX12::PipelineState_DX12(PipelineDescription& desc, ShaderInputLayoutRef inputLayout) 
    {
        HRESULT hr;
        shaderInputLayout = std::reinterpret_pointer_cast<ShaderInputLayout_DX12>(inputLayout);


        // compile shaders
        ID3DBlob* signatureBlob = nullptr;
        ID3DBlob* errorBlob = nullptr;
        ID3DBlob* vertexShader = nullptr;
        ID3DBlob* pixelShader = nullptr;

        std::wstring path(desc.vertexShader.fileName); path = L"Shaders/" + path + L".hlsl";
        hr = D3DCompileFromFile(path.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, desc.vertexShader.entrypoint, "vs_5_1", 0, 0, &vertexShader, &errorBlob);
        DFS_ASSERT_MSG(SUCCEEDED(hr), (const char*)errorBlob->GetBufferPointer());

        path = desc.pixelShader.fileName; path = L"Shaders/" + path + L".hlsl";
        hr = D3DCompileFromFile(path.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, desc.pixelShader.entrypoint, "ps_5_1", 0, 0, &pixelShader, &errorBlob);
        DFS_ASSERT_MSG(SUCCEEDED(hr), (const char*)errorBlob->GetBufferPointer());

        if (signatureBlob) { signatureBlob->Release(); signatureBlob = nullptr; };
        if (errorBlob) { errorBlob->Release(); errorBlob = nullptr; };

        D3D12_GRAPHICS_PIPELINE_STATE_DESC psDesc = {};        

        // rootsig and shaders
        psDesc.pRootSignature = shaderInputLayout->rootSig;
        psDesc.VS.pShaderBytecode = vertexShader->GetBufferPointer();
        psDesc.VS.BytecodeLength = vertexShader->GetBufferSize();
        psDesc.PS.pShaderBytecode = pixelShader->GetBufferPointer();
        psDesc.PS.BytecodeLength = pixelShader->GetBufferSize();
        psDesc.SampleMask = UINT_MAX;

        // blend
        psDesc.BlendState = {};
        psDesc.BlendState.AlphaToCoverageEnable = desc.blendDesc.aphaToCoverageEnabled;
        psDesc.BlendState.IndependentBlendEnable = FALSE;
        D3D12_RENDER_TARGET_BLEND_DESC defaultRTBDesc = {};
        defaultRTBDesc.BlendEnable = desc.blendDesc.blendEnabled;
        defaultRTBDesc.LogicOpEnable = desc.blendDesc.logicOpEnabled;
        defaultRTBDesc.SrcBlend = (D3D12_BLEND)desc.blendDesc.sourceBlend;
        defaultRTBDesc.DestBlend = (D3D12_BLEND)desc.blendDesc.destinationBlend;
        defaultRTBDesc.BlendOp = (D3D12_BLEND_OP)desc.blendDesc.blendOperation;
        defaultRTBDesc.SrcBlendAlpha = (D3D12_BLEND)desc.blendDesc.sourceBlendAlpha;
        defaultRTBDesc.DestBlendAlpha = (D3D12_BLEND)desc.blendDesc.destinationBlendAlpha;
        defaultRTBDesc.BlendOpAlpha = (D3D12_BLEND_OP)desc.blendDesc.blendOperationAlpha;
        defaultRTBDesc.LogicOp = (D3D12_LOGIC_OP)desc.blendDesc.logicalOperation;
        defaultRTBDesc.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
        for (UINT i = 0; i < D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT; i++) {
            psDesc.BlendState.RenderTarget[i] = defaultRTBDesc;
        }

        // rasterizer
        psDesc.RasterizerState = {
            .FillMode = desc.rasterizer.wireframe ? D3D12_FILL_MODE_WIREFRAME : D3D12_FILL_MODE_SOLID,
            .CullMode = (D3D12_CULL_MODE)desc.rasterizer.cullmode,
            .FrontCounterClockwise = desc.rasterizer.frontCounterClockwise,
            .DepthBias = desc.rasterizer.depthBias,
            .DepthBiasClamp = desc.rasterizer.depthBiasClamp,
            .DepthClipEnable = desc.rasterizer.depthClipEnabled,
            .MultisampleEnable = desc.rasterizer.multisampleEnabled,
            .AntialiasedLineEnable = desc.rasterizer.antialiasedLineEnabled,
            .ForcedSampleCount = desc.rasterizer.forcedSampleCount,
            .ConservativeRaster = desc.rasterizer.conservativeRaster ? D3D12_CONSERVATIVE_RASTERIZATION_MODE_ON : D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF
        };

        // depth
        psDesc.DepthStencilState = {
            .DepthEnable = FALSE,
            .DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL,
            .DepthFunc = D3D12_COMPARISON_FUNC_GREATER,

            .StencilEnable = FALSE,
            .StencilReadMask = D3D12_DEFAULT_STENCIL_READ_MASK,
            .StencilWriteMask = D3D12_DEFAULT_STENCIL_WRITE_MASK,

            .FrontFace = {
                .StencilFailOp = D3D12_STENCIL_OP_KEEP,
                .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
                .StencilPassOp = D3D12_STENCIL_OP_KEEP,
                .StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS,
            },

            
            .BackFace{
                .StencilFailOp = D3D12_STENCIL_OP_KEEP,
                .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
                .StencilPassOp = D3D12_STENCIL_OP_KEEP,
                .StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS,
            }
        };

        // input
        psDesc.InputLayout.NumElements = 0;
        psDesc.InputLayout.pInputElementDescs = nullptr;
        psDesc.IBStripCutValue = D3D12_INDEX_BUFFER_STRIP_CUT_VALUE_DISABLED;
        psDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
        psDesc.NumRenderTargets = 1;
        psDesc.RTVFormats[0] = (DXGI_FORMAT)desc.renderTargetsFormat;
        psDesc.SampleDesc.Count = desc.sampleCount;
        psDesc.SampleDesc.Quality = desc.sampleQuality;

        // finaly make the pipeline
        hr = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice().lock()->CreateGraphicsPipelineState(&psDesc, IID_PPV_ARGS(&pipelineState));
        DFS_ASSERT(SUCCEEDED(hr));

        vertexShader->Release();
        vertexShader = nullptr;
        pixelShader->Release();
        pixelShader = nullptr;
    }

    PipelineState_DX12::~PipelineState_DX12()
    {
        pipelineState->Release();
        pipelineState = nullptr;
    }

    void PipelineState_DX12::Bind()
    {
        auto cmdList = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList().lock();
        ID3D12DescriptorHeap* heaps[] = { Texture_DX12::Heap() };
        cmdList->SetDescriptorHeaps(1, heaps);
        cmdList->SetGraphicsRootSignature(shaderInputLayout->rootSig);
        cmdList->SetPipelineState(pipelineState);

    }

    void PipelineState_DX12::UnBind()
    {
    }
}