#pragma once

#ifndef RENDERER_COMMON_H
#define RENDERER_COMMON_H

#if defined(__cplusplus)
#include <Defenestrate/types.h>

#define SEMANTIC(name) ;

#else // hlsl

#define SEMANTIC(name) : name;

#endif


struct VS_IN
{
	float3 pos SEMANTIC(POSITION)
};

struct VS_OUT
{
	float4 pos SEMANTIC(SV_POSITION)
	float3 worldPos SEMANTIC(WORLD)
	int instanceID SEMANTIC(INSTANCE_ID)
};

#endif