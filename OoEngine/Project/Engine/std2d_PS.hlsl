#include "registerBinding.hlsli"
#include "struct.hlsli"
#include "func.hlsli"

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
{   //? 텍스쳐가 바인딩 안 되면 마젠타 전체 출력
    float4 vColor = float4(1.f, 0.f, 1.f, 1.f);    
      
    if (g_UseAnim2D)
    {
        float2 vUV = g_vLeftTop + (g_vSlizeSize * _input.vUV) - g_vOffset;
        vColor = g_anim2d_tex.Sample(g_sam_1, vUV);
        
        //vColor = float4(1.f, 1.f, 1.f, 1.f); // 애님있음 - 흰
    }
    else
    {
        if (g_btex_0)
        {
        // 원래 텍스쳐 샘플링 코드
            vColor = g_tex_0.Sample(g_sam_1, _input.vUV);
            //vColor = float4(1.f, 1.f, 0.f, 1.f); //  텍스쳐는 있음 - 노랑
            ////saturate 0 ~ 1 을 넘지 않게 보정
            //float fAlpha = 1.f - saturate(dot(vColor.rb, vColor.rb) / 2.f);
        
            //if (fAlpha < 0.1f)
            //{
            //    // 픽셀 쉐이더를 중간에 폐기처리
            //    discard; //clip(-1);            
            //}
        }
    }
    
    float3 vLightPow = float3(0.f, 0.f, 0.f);
    for (int i = 0; i < g_Light2DCount; ++i)
    {
        vLightPow += CalculateLight2D(i, _input.vWorldPos);
    }
    vColor.rgb *= vLightPow;
    
    if (0.f == vColor.a)
        discard;   
    
    //! Test : Dynamic Mtrl
    if (g_int_0)
    {       
        vColor.r *= 1.5f;
    }
    
        return vColor;
    }