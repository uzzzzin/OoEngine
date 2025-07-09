#include "registerBinding.hlsli"
// -----------------------------------------
//! Particle Material Parameter       
// -----------------------------------------

struct GS_PARTICLE_OUT // PS_INPUT
{
    float4 vPosition : SV_POSITION;
    float2 vUV : TEXCOORD;
    uint InstID : FOG;
};

float4 main(GS_PARTICLE_OUT _in) : SV_TARGET
{
    float4 vOutColor = (float4) 0.f;
    vOutColor = float4(1.f, 0.f, 0.f, 1.f); 
    return vOutColor;
}