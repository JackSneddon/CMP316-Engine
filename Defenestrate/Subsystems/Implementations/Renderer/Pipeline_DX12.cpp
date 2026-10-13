#include "Pipeline_DX12.h"
namespace Defenestrate
{
    ShaderInputLayout_DX12::ShaderInputLayout_DX12(InputLayoutDescription&& layout)
    {
    }
    ShaderInputLayout_DX12::~ShaderInputLayout_DX12()
    {
    }



    PipelineState_DX12::PipelineState_DX12(PipelineDescription&& desc, ShaderInputLayoutRef inputLayout) 
    {
        this->inputLayout = inputLayout;
    }
    PipelineState_DX12::~PipelineState_DX12()
    {
    }
}