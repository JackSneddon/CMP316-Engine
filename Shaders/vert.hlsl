#define __HLSL__ 1
#include "RendererCommon.h"

StructuredBuffer<InstanceData> Instances : register(t0, space0);

cbuffer cb0 : register(b0)
{
    uint StartInstance;
}

cbuffer FRAEMDATA : register(b1, space0)
{
    FrameData frame;
}

// Vertex Shader
VS_OUT main(uint vertID : SV_VertexID, uint instanceID : SV_InstanceID)
{
    VS_OUT output;
    
    uint idx = StartInstance + instanceID;
    output.instanceID = idx;
    
    output.pos = mul(Instances[idx].transform, float4(Quad[vertID] + QuadOffset[vertID], 0, 1));
    output.UV = saturate(Quad[vertID]);

    output.worldPos = output.pos;
    output.pos = mul(frame.view, output.pos);
    output.pos = mul(frame.projection, output.pos);
    
    return output;
}