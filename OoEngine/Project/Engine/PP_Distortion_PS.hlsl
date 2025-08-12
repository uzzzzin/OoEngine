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

float4 main(VS_OUT _in) : SV_TARGET
{
    // 텍스쳐가 바인딩 안 되면 마젠타 전체 출력
    float4 vOutColor = float4(1.0f, 0.f, 1.f, 1.0f);
    
    if (g_btex_0)
    {
        vOutColor = g_tex_0.Sample(g_sam_0, _in.vUV);
        vOutColor = (vOutColor.r + vOutColor.g + vOutColor.b) / 3.f;
        //vOutColor.r *= 2.f;
    }
   
    return vOutColor;
}