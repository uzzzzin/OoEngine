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

VS_OUT main(VS_IN _in ) : SV_POSITION
{
    VS_OUT output = (VS_OUT) 0.f;
    output.vPosition = float4(_in.vPos * 2.f, 1.f); // Local -0.5 ~ 0.5 -> NDC -1 ~ 1

    return output;
}