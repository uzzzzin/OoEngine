#include "registerBinding.hlsli"
#include "func.hlsli"
#include "particle_.hlsli"

float4 main(GS_PARTICLE_OUT _in) : SV_TARGET
{
    float4 vOutColor = (float4) 0.f;
    
    //return float4(1.f, 0.f, 1.f, 1.f);
    
    if (g_btex_0)
    {
        vOutColor = g_tex_0.Sample(g_sam_1, _in.vUV); 
        vOutColor *= ParticleBuffer[_in.InstID].vColor;
    }
    else
    {
        vOutColor = float4(1.f, 0.f, 1.f, 1.f);

    }
     
    return vOutColor;
}