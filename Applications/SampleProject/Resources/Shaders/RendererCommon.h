#pragma once

#ifndef RENDERER_COMMON_H
#define RENDERER_COMMON_H

#if defined(__cplusplus)
#include <Defenestrate/types.h>
#include <Defenestrate/macros.h>

#define SEMANTIC(name) ;
#define nointerpolation 

#else // hlsl

#define SEMANTIC(name) : name;

#endif

static float2 Quad[6] =
{
		float2(0, 0),
		float2(0, -1),
		float2(1, -1),
		float2(1, -1),
		float2(1, 0),
		float2(0, 0)
};

static float2 QuadOffset[6] =
{
		float2(-0.5,  0.5)	,
		float2(-0.5, -0.5),
		float2(0.5, -0.5),
		float2(0.5, -0.5),
		float2(0.5, 0.5),
		float2(-0.5, 0.5)
};

struct InstanceData
{
	uint textureID;
	float4 colour;

	/*float2 UVScale;
	float2 UVOffset;*/

	matrix transform;

#if defined(__cplusplus)
	InstanceData() = default;
	DEFAULT_COPY_MOVE(InstanceData);
#endif
};

struct FrameData
{
	matrix view;
	matrix projection;
};

struct VS_IN
{
	float3 pos SEMANTIC(POSITION)
	float3 normal SEMANTIC(NORMAL)
	float2 uv SEMANTIC(TEXCOORD0)
};

struct VS_OUT
{
	float4 pos SEMANTIC(SV_POSITION)
	float3 worldPos SEMANTIC(WORLD)
	float3 normal SEMANTIC(NORMAL)
	float2 UV SEMANTIC(TEXCOORD0)

	nointerpolation int instanceID SEMANTIC(SV_InstanceID)
};

#endif