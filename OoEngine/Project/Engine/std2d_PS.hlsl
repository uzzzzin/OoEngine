#include "struct.hlsli"

Texture2D g_tex_0 : register(t0);
SamplerState g_sam_0 : register(s0);
SamplerState g_sam_1 : register(s1);

float4 main(VS_OUT _input) : SV_Target
{ 
    float4 vColor = g_tex_0.Sample(g_sam_0, _input.vUV);
    
    return vColor;
}
