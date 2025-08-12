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

VS_OUT main(VS_IN _in)
{  
    VS_OUT output = (VS_OUT) 0.f;
    
    output.vPosition = mul(float4(_in.vPos, 1.f), g_matWVP);
    output.vUV = _in.vUV;
    
    return output;

}

//// 렌더타겟 화면 전체를 가져옴. (postprocess 테스트용 흑백 필터)
//VS_OUT main(VS_IN _in)
//{
//    VS_OUT output = (VS_OUT) 0.f;
    
//    output.vPosition = float4(_in.vPos * 2.f, 1.f);
//    output.vUV = _in.vUV;
    
//    return output;
//}