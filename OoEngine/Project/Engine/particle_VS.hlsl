#include "registerBinding.hlsli"

// -----------------------------------------
//! Particle Material Parameter       
// -----------------------------------------

struct VS_PARTICLE_IN
{
    float3 vPos : POSITION;
    float2 vUV : TEXCOORD;
    uint InstID : SV_InstanceID;
};

struct VS_PARTICLE_OUT
{
    float3 vPos : POSITION;
    float2 vUV : TEXCOORD;
    uint InstID : FOG;
};

VS_PARTICLE_OUT main(VS_PARTICLE_IN _in)
{
    VS_PARTICLE_OUT output = (VS_PARTICLE_OUT) 0.f;
    
    //float3 vWorldPos = _in.vPos * ParticleBuffer[_in.InstID].vWorldScale + ParticleBuffer[_in.InstID].vWorldPos;
    //float4 vViewPos = mul(float4(vWorldPos, 1.f), g_matView);
    //float4 vProjPos = mul(vViewPos, g_matProj);
    
    //output.vPosition = vProjPos;
    output.vPos = _in.vPos;
    output.vUV = _in.vUV;
    output.InstID = _in.InstID; // 인스턴스 ID를 PS에서도 쓸 수 있게 넘겨줘요.
    
    return output;
}