#include "registerBinding.hlsli"

// -----------------------------------------
//! Define    
#define Particle CS_ParticleBuffer[_ThreadID.x]
#define ParticleBufferSize g_int_0
#define SpawnCount SpawnCountBuffer[0].spawnCount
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
    
   
    
    if (0 == Particle.Active)
    {
        int CurSpawnCount = SpawnCount; // 이번 틱에서 활성화 가능한 파티클 수
        
        while (SpawnCount > 0)
        {
            int OriginValue = 0; // = Origin Spawn Count
            // SpawnCount 기존값이 OriginValue로 들어가고 SpawnCount는 값이 SpawnCount -1로 변경됨.
            // InterlockedExchange 함수가 실행되는 순간 인자값은 고정되는거임,
            
            InterlockedExchange(SpawnCount, SpawnCount - 1, OriginValue);
            // Active 실패한 쓰레드도 반복문에 의해 다시 InterlockedExchange를 통해 대기열에 들어갈 수 있음.
        
            if (CurSpawnCount == OriginValue) // 이 코드를 실행하면서도 쓰레드가 더 재빠르게 InterlockedExchange 함수 실행중
            {
                Particle.Active = 1;
                break; // 성공한 쓰레드는 탈출
                // 성공해서 break된 쓰레드는 또 아래의 각자 할 일을 함.
            }
            CurSpawnCount = SpawnCount; // -1된 SpawnCount 개수를 현재의 SpawnCount로 갱신해주면서,
            // CurSpawnCount를 갱신하는 동안에도 다른 스레드는 병렬로 실행되는중 -> 결국 성공이 간헐적으로 발생하는 구조.
            // 성공 - 실패 - 실패 - 실패 - 실패...... 성공 << 이런 식
            //! CurSpawnCount는 쓰레드 InterlockedExchange 보다 뒤늦게 갱신.
            //! 다음 스레드들이 1~N회 실패 반복 → CurSpawnCount 갱신 → 다음 성공
            //// 생각의 흐름대로 정리한 것..
            //// 초기 SpawnCount가 5라 가정했을 떄, 첫 쓰레드가 조건에 들어와 break 되던 말던 OriginValue에 값만 넣은 후에 다음 쓰레드는 계산 시작한거네?
            //// 아래 코드는 SpawnCount는 4고 Value도 4고 OriginValue도 4라서 조건에 안 들어가 실패하고 CurSpawnCount를 4로 바꾸는거고?
            //// 아 그러면 성공실패성공실패 보다는 성공실패실패실패실패...성공이겠다 맞아?
            //// CurSpawnCount = SpawnCount 대입하는 코드를 진행하는 와중에도 다음 쓰레드는 계속 할일을 할 거 아냐?      
        }

    }
    else// true == Particle.Active --> tick돌아야 함
    {
        Particle.vWorldPos.y += 50.f * g_dt;
    }

}