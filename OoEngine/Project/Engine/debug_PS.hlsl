#include "struct.hlsli"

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

static float g_Thickness = 0.05f;

float4 main(VS_OUT _input) : SV_Target
{
    float4 vDebugColor = (float4) 0.f;
    
    if (g_Thickness <= _input.vUV.x && _input.vUV.x <= (1.f - g_Thickness)
        && g_Thickness <= _input.vUV.y && _input.vUV.y <= (1.f - g_Thickness))
    {
        discard;
    }
    
    vDebugColor = g_vec4_0;
    vDebugColor.a = 1.f;
    
    return vDebugColor;
}
