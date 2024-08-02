
cbuffer TRANSFORM : register(b0)
{
    row_major float4x4 g_matWorld;
}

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


float4 main(VS_OUT _input) : SV_Target
{ 
    return _input.vColor;
}
