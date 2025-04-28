#include "registerBinding.hlsli"
#include "struct.hlsli"

struct VS_IN
{
    float3 vPos : POSITION; // (POSITION0) Sementic Idx : 0
    float4 vColor : COLOR;
    float2 vUV : TEXCOORD;
};

struct VS_OUT
{
    float4 vPosition : SV_Position; // SystemValue Semamtic
    float4 vColor : COLOR;
    float2 vUV : TEXCOORD;
    
    float3 vWorldPos : POSITION;
};

VS_OUT main(VS_IN _input)
{
    VS_OUT output = (VS_OUT) 0.f;
    
    // ·ÎÄÃ(¸ðµ¨) ÁÂÇ¥¸¦ -> ¿ùµå -> ºä -> Åõ¿µ
    output.vPosition = mul(float4(_input.vPos, 1.f), g_matWVP);
            
    output.vColor = _input.vColor;
    output.vUV = _input.vUV;
    
    output.vWorldPos = mul(float4(_input.vPos, 1.f), g_matWorld);
    
    return output;
}