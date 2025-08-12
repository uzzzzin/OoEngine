#include "registerBinding.hlsli"

struct VS_IN
{
    float3 vPos : POSITION;
    float2 vUV : TEXCOORD;
};


struct VS_OUT
{
    float4 vPosition : SV_Position;
};

float4 main(VS_OUT _in) : SV_TARGET
{
	return float4(1.0f, 0.f, 0.f, 1.0f);
}