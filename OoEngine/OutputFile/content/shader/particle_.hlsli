#pragma once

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

struct GS_PARTICLE_OUT // PS_INPUT
{
    float4 vPosition : SV_POSITION;
    float2 vUV : TEXCOORD;
    uint InstID : FOG;
};