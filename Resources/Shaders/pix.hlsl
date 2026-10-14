#define __HLSL__ 1
#include "RendererCommon.h"

StructuredBuffer<InstanceData> Instances : register(t0, space0);
SamplerState sample : register(s0);

float4 main(VS_OUT input) : SV_TARGET
{
    Texture2D<float4> tex = ResourceDescriptorHeap[NonUniformResourceIndex(Instances[input.instanceID].textureID)];
    return saturate(tex.Sample(sample, input.UV) * Instances[input.instanceID].colour);
    //return float4(input.UV.x, input.UV.y, 0.f, 1.f);
}