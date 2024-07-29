#ifndef _STD2D
#define _STD2D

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
};

VS_OUT VS_Std2D(VS_IN _input)
{
    VS_OUT output = (VS_OUT) 0.f;
    
    output.vPosition = float4(_input.vPos.xy, 0.f, 1.f);
    output.vColor = _input.vColor;
    output.vUV = _input.vUV;
    
    return output;
}

float4 PS_Std2D(VS_OUT _input) : SV_Target
{
    //return float4(1.f, 0.f, 0.f, 1.f);
    
    return _input.vColor;
}

#endif