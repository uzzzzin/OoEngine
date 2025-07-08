#include "registerBinding.hlsli"

// -----------------------------------------
//! Particle Material Parameter       
// -----------------------------------------

struct VS_PARTICLE_IN
{
    float3 vPos : POSITION;
    float2 vUV : TEXCOORD;
    uint vInstID : SV_InstanceID;
};

struct VS_PARTICLE_OUT
{
    float4 vPosition : SV_Position;
    float2 vUV : TEXCOORD;
};

VS_PARTICLE_OUT main(VS_PARTICLE_IN _in)
{
    VS_PARTICLE_OUT output = (VS_PARTICLE_OUT) 0.f;
    
    float3 vWorldPos = _in.vPos * ParticleBuffer[_in.vInstID].vWorldScale + ParticleBuffer[_in.vInstID].vWorldPos;
    float4 vViewPos = mul(float4(vWorldPos, 1.f), g_matView);
    float4 vProjPos = mul(vViewPos, g_matProj);
    
    output.vPosition = vProjPos;
    output.vUV = _in.vUV;
    
    return output;
}