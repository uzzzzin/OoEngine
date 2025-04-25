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

VS_OUT main(VS_IN _input)
{
    VS_OUT output = (VS_OUT) 0.f;
    
    output.vPosition = mul(float4(_input.vPos, 1.f), g_matWVP);
    output.vUV = _input.vUV;
    
    return output;
}