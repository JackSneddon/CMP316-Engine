#define __HLSL__ 1
#include "RendererCommon.h"

float4 main(VS_OUT input) : SV_TARGET
{
    return float4(input.pos.x, input.pos.y, 1.f, 1.f);
}