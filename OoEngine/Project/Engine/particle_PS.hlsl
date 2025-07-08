#include "registerBinding.hlsli"
// -----------------------------------------
//! Particle Material Parameter       
// -----------------------------------------
#define curIdx g_int_0 // 현재 파티클 인덱스

struct VS_PARTICLE_IN
{
    float3 vPos : POSITION;
    float2 vUV : TEXCOORD;
};

struct VS_PARTICLE_OUT
{
    float4 vPosition : SV_Position;
    float2 vUV : TEXCOORD;
};

float4 main(VS_PARTICLE_OUT _in) : SV_TARGET
{
    float4 vOutColor = (float4) 0.f;

    vOutColor = float4(1.f, 0.f, 0.f, 1.f);
    
    return vOutColor;
}