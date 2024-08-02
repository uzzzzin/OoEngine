#include "struct.hlsli"

float4 main(VS_OUT _input) : SV_Target
{ 
    _input.vColor.a = 1.f;
    return _input.vColor;
}
