#include "struct.hlsli"

Texture2D g_tex_0 : register(t0);
SamplerState g_sam_0 : register(s0);
SamplerState g_sam_1 : register(s1);

VS_OUT main(VS_IN _input)
{
    VS_OUT output = (VS_OUT) 0.f;
    
    // ·ÎÄÃ(¸ðµ¨) ÁÂÇ¥¸¦ -> ¿ùµå -> ºä -> Åõ¿µ
    output.vPosition = mul(float4(_input.vPos, 1.f), g_matWVP);
            
    output.vColor = _input.vColor;
    output.vUV = _input.vUV;
    
    return output;
}