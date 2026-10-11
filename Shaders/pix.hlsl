#define __HLSL__ 1
#include "RendererCommon.h"

StructuredBuffer<InstanceData> Instances : register(t0, space0);

float4 main(VS_OUT input) : SV_TARGET
{
    return Instances[input.instanceID].colour;
}