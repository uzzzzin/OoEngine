#include "RegisterBinding.hlsli"

RWTexture2D<float4> TargetTex : register(u0);

// -----------------------------------------
//! Const Buffer Parameter       
// -----------------------------------------
// VEC2_0 : texture (Width, Height)
// VEC4_0 : clear Color
#define textureSize g_vec2_0
#define clearColor g_vec4_0

[numthreads(32, 32, 1)]
void main(int3 _ThreadID : SV_DispatchThreadID )
{
    if (_ThreadID.x >= textureSize.x || _ThreadID.y >= textureSize.y)
    {
        return; // 범위를 벗어난거니 쓰레드는 일하면 안 됨.
    }
    
    TargetTex[_ThreadID.xy] = clearColor;
}