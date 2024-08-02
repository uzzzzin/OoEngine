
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

VS_OUT main(VS_IN _input)
{
    VS_OUT output = (VS_OUT) 0.f;
    
    output.vPosition = mul(float4(_input.vPos, 1.f), g_matWorld);
    output.vColor = _input.vColor;
    output.vUV = _input.vUV;
    
    
    return output;
}