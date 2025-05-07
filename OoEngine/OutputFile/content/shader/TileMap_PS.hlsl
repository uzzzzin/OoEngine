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
    float4 vColor = float4(1.f, 0.f, 1.f, 1.f);
       
    if (g_btex_0)
    {
        vColor = g_tex_0.Sample(g_sam_1, _input.vUV);
    }
    
    return vColor;
}