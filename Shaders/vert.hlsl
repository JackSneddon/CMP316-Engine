#define __HLSL__ 1
#include "RendererCommon.h"

cbuffer cb0 : register(b0)
{
    uint StartInstance;
}

// Vertex Shader
VS_OUT main(VS_IN input, uint instanceID : SV_InstanceID)
{
    VS_OUT output;
    
    uint idx = StartInstance + instanceID;
    output.instanceID = idx;
    output.pos = float4(input.pos, 1.f);
    
    // Compute the rotation matrix
    float rotation_speed = -0.00035f;
    
    float cosTheta = cos(instanceID * rotation_speed);
    float sinTheta = sin(instanceID * rotation_speed);
    
    output.pos.x += cosTheta;
    output.pos.y += sinTheta;
    
    float2 rotated_pos;
    rotated_pos.x = output.pos.x * cosTheta - output.pos.y * sinTheta;
    rotated_pos.y = output.pos.x * sinTheta + output.pos.y * cosTheta;
    
    output.pos = float4(rotated_pos.x, rotated_pos.y, 0.0f, 1.0f);
    output.worldPos = output.pos;

    return output;
}