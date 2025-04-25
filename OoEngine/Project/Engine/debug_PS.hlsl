#include "registerBinding.hlsli"

struct VS_IN
{
    float3 vPos : POSITION;
    float2 vUV : TEXCOORD;
};

struct VS_OUT
{
    float4 vPosition : SV_Position;
    float2 vUV : TEXCOORD;
};

float4 main(VS_OUT _input) : SV_Target
{
    float4 vDebugColor = (float4) 0.f;
   
    vDebugColor = g_vec4_0;
    vDebugColor.a = 1.f;
    
    return vDebugColor;
}
