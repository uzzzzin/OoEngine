

RWTexture2D<float4> TargetTex : register(u0);

[numthreads(32, 32, 1)]
void main(int3 _ThreadID : SV_DispatchThreadID )
{
    TargetTex[_ThreadID.xy] = float4(1.f, 0.f, 0.f, 1.f);
}