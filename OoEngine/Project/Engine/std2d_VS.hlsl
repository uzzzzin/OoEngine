#include "struct.hlsli"

VS_OUT main(VS_IN _input)
{
    VS_OUT output = (VS_OUT) 0.f;
    
    // ·ÎÄÃ(¸ðµ¨) ÁÂÇ¥¸¦ -> ¿ùµå -> ºä -> Åõ¿µ
    float4 vWorldPos = mul(float4(_input.vPos, 1.f), g_matWorld);
    float4 vViewPos = mul(vWorldPos, g_matView);
    float4 vProjPos = mul(vWorldPos, g_matProj);
            
    output.vPosition = vProjPos;
    output.vColor = _input.vColor;
    output.vUV = _input.vUV;
    
    
    return output;
}