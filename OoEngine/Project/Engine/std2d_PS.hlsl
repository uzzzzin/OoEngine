#include "struct.hlsli"

float4 main(VS_OUT _input) : SV_Target
{ 
    //float4 vColor = g_tex_0.Sample(g_sam_0, _input.vUV);
    
    //if (g_int_0) //! Test Code : Material ConstBuffer 
    //{
    //    vColor = float4(1.f, 1.f, 0.f, 1.f);
    //}
    
    //return vColor;
    //=========================================
    //uint width = 0;
    //uint height = 0;
    //g_tex_1.GetDimensions(width, height);
    
    float4 vColor = float4(1.f, 0.f, 1.f, 1.f);
    
    if (g_btex_0)
    {
        vColor = g_tex_0.Sample(g_sam_1, _input.vUV);
        
        //saturate 0 ~ 1 을 넘지 않게 보정
        float fAlpha = 1.f - saturate(dot(vColor.rb, vColor.rb) / 2.f);
        
        if (fAlpha < 0.1f)
        {
            // 픽셀 쉐이더를 중간에 폐기처리
            discard; //clip(-1);            
        }
    }
    
    return vColor;
}
