#define __HLSL__ 1
#include "RendererCommon.h"

float4 main(VS_OUT input) : SV_TARGET
{
    return float4(input.pos.xyz, 1.0);
}