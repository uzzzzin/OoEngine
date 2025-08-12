#include "registerBinding.hlsli"

struct VS_IN
{
    float3 vPos : POSITION;
    float2 vUV : TEXCOORD;
};

struct VS_OUT
{
    float4 vPosition : SV_Position;
    float2 vUV : TEXCOORD;
};

float4 main(VS_OUT _in) : SV_TARGET
{
    // 텍스쳐가 바인딩 안 되면 마젠타 전체 출력
    float4 vOutColor = float4(1.0f, 0.f, 1.f, 1.0f);
    
    if (g_btex_0)
    {
        // PS에 들어온 SV_Position은 픽셀 단위의 Screen좌표임.
        // 전체 해상도에서 좌표를 나누면 Screen 어디에 위치해있는지 UV로의 비율을 알 수 있음.
        float2 vScreenUV = _in.vPosition.xy / g_RenderResolution;
        
        float2 vOffsetUV = float2(0.f, 0.f);
        
        // Distortion 효과를 위한 NoiseTexture
        if (g_btex_1)
        {
            _in.vUV.x += g_time * 0.1f;
            
            vOffsetUV = g_tex_1.Sample(g_sam_0, _in.vUV);
            vOffsetUV -= 0.5f; // 원점으로 이동
            vOffsetUV *= 0.1f; // 세기 조정
        }
        
        vOutColor = g_tex_0.Sample(g_sam_0, vOffsetUV + vScreenUV);
        // 잘 보이도록 색 임시 조정
        //vOutColor.r *= 1.5f; 
    }
   
    return vOutColor;
}