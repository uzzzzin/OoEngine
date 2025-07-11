#include "registerBinding.hlsli"

// -----------------------------------------
//! Define    
#define Particle CS_ParticleBuffer[_ThreadID.x]
#define ParticleBufferSize g_int_0
// -----------------------------------------

[numthreads(32, 1, 1)]
void main( uint3 _ThreadID : SV_DispatchThreadID ) // _ThreadID : ParticleBuffer Index
{
    if (_ThreadID.x >= ParticleBufferSize)
    {
        // ThreadID는 그룹 수에 맞춰 배정됨.
        // 파티클 버퍼에 든 파티클 개수보다 많이 배정될 수 있음
        // 파티클 버퍼의 사이즈보다 큰 쓰레드ID는 잘못된 접근
        return;
    }

    Particle.vWorldPos.y += 50.f * g_dt;
}