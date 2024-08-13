#include "struct.hlsli"

Texture2D g_tex_0 : register(t0);
SamplerState g_sam_0 : register(s0);

float4 main(VS_OUT _input) : SV_Target
{ 
    float4 vColor = g_tex_0.Sample(g_sam_0, _input.vUV);
    
    //if (vColor.a <= 0.1f)
    //{
    //    vColor.rgba = float4(1.f, 0.f, 0.f, 1.f);
    //}
    
    //float Aver = (vColor.r + vColor.g + vColor.b) / 3.f;
    //vColor.rgb = float3(Aver, Aver, Aver);    
    //vColor.a = 1.f;
    
    return vColor;
}
