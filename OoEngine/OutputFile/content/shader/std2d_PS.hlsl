#include "registerBinding.hlsli"
#include "struct.hlsli"

struct VS_IN
{
    float3 vPos : POSITION; // Sementic
    float4 vColor : COLOR;
    float2 vUV : TEXCOORD;
};

struct VS_OUT
{
    float4 vPosition : SV_Position;
    float4 vColor : COLOR;
    float2 vUV : TEXCOORD;
    
    float3 vWorldPos : POSITION;
};

float4 main(VS_OUT _input) : SV_Target
{  
    float4 vColor = float4(1.f, 1.f, 1.f, 1.f);    
      
    if (g_UseAnim2D)
    {
        float2 vUV = g_vLeftTop + (g_vSlizeSize * _input.vUV) - g_vOffset;
        vColor = g_anim2d_tex.Sample(g_sam_1, vUV);
    }
    else
    {
        if (g_btex_0)
        {
        // 원래 텍스쳐 샘플링 코드
            vColor = g_tex_0.Sample(g_sam_1, _input.vUV);
            
        ////! Light2D SB Test
        //    vColor = g_Data[0]; // RenderMgr_Init에서 설정한 값.
        //    vColor.a = 1.f;
        
        ////saturate 0 ~ 1 을 넘지 않게 보정
        //    float fAlpha = 1.f - saturate(dot(vColor.rb, vColor.rb) / 2.f);
        
        //    if (fAlpha < 0.1f)
        //    {
        //// 픽셀 쉐이더를 중간에 폐기처리
        //        discard; //clip(-1);            
        //    }
        }
    }
    
    float3 vLightPow = float3(0.f, 0.f, 0.f);
    
    if (0 == g_Light2DBuffer[0].LightType) // Directional Light
    {
        vLightPow = g_Light2DBuffer[0].vAmbient.rgb + g_Light2DBuffer[0].vColor.rgb; // 최소한의 빛 세기 + 기본
    }
    else if (1 == g_Light2DBuffer[0].LightType) // Point Light
    {
        float dist = distance(g_Light2DBuffer[0].vWorldPos.xy, _input.vWorldPos.xy); // 현재 PS에 들어온 GO와 광원의 거리
        
        if (dist < g_Light2DBuffer[0].fRadius) // 위에서 구한 거리와 광원의 빛이 닿을 거리를 비교해요
        {
            vLightPow = g_Light2DBuffer[0].vColor.rgb;
        }
    }
    else // Spot Light
    {
        
    }
   
    vColor.rgb *= vLightPow;
    return vColor;
}