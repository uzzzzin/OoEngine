#include "struct.hlsli"

VS_OUT main(VS_IN _input)
{
    VS_OUT output = (VS_OUT) 0.f;
    
    // ·ÎÄÃ(¸ðµ¨) ÁÂÇ¥¸¦ -> ¿ùµå -> ºä -> Åõ¿µ
    output.vPosition = mul(float4(_input.vPos, 1.f), g_matWVP);
            
    output.vColor = _input.vColor;
    output.vUV = _input.vUV;
    
    return output;
}