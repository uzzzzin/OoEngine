#include "registerBinding.hlsli"

// -----------------------------------------
//! Define    
#define PI 3.1415926535f
#define Particle CS_ParticleBuffer[_ThreadID.x]
#define ParticleBufferSize g_int_0
#define SpawnCount SpawnCountBuffer[0].spawnCount
#define ParticleGOPos g_vec4_0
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
        
        while (CurSpawnCount > 0)
        {
            int OriginValue = 0; // = Origin Spawn Count
            // SpawnCount 기존값이 OriginValue로 들어가고 SpawnCount는 값이 SpawnCount -1로 변경됨.
            // InterlockedExchange 함수가 실행되는 순간 인자값은 고정되는거임,
            
            //InterlockedExchange(SpawnCount, SpawnCount - 1, OriginValue);
            InterlockedCompareExchange(SpawnCount, CurSpawnCount, SpawnCount - 1, OriginValue);
            // Active 실패한 쓰레드도 반복문에 의해 다시 InterlockedCompareExchange를 통해 대기열에 들어갈 수 있음.
            //! InterlockedCompareExchange를 쓰는 이유는
            // 쓰레드들이 병렬로 계속 동작하면서 CurSpawnCount값이 작아졌는데,
            // 예를 들면 초기 SpawnCount가 큰 상태에서 아직 시작하지 않은 쓰레드가 실행된다면 (1회차이지만 다른 쓰레드에 의해 순서가 밀린 상태였음)
            // SpawnCount-1은 초기의 큰 값인 상태에서, SpawnCount 값으로 덮기 때문에, 밑에서 CurSpawnCount = SpawnCount; 로 더 큰 값으로 덮어버린다면
            // 다시 CurSpawnCount가 커져서, 같은 처지였던 다른 쓰레드들도 다음 병렬 차례에 Active 될 수 있음.
            // 개수가 다시 늘어나는거니.. 
            //! SpawnCount를 줄이기 전에 초기값, 이전값을 들고 있는 뒤늦게 실행된 오래된 스레드가 성공해버리는 걸 막기 위해
            //! InterlockedCompareExchange()를 사용해 최신 CurSpawnCount와 SpawnCount가 같은 조건일 때만 함수를 실행할 수 있도록 한다
            //  조건이 부합하지 않을 때는 SpawnCount-1이 아니라 현재의 SpawnCount 값이 OriginValue가 됨.
            // 
        
            if (CurSpawnCount == OriginValue) // 이 코드를 실행하면서도 쓰레드가 더 재빠르게 InterlockedExchange 함수 실행중
            {
                float2 vUV = (float2)0.f;
                
                // 쓰레드 별로 Random값을 추출할 수 있음.
                // UV.x : 각 쓰레드 ID를 전체 파티클 개수로 나눠 균일하고 쓰레드 별로 다른 랜덤 값 추출 가능 + 시간에 따라 우측으로 조금씩 이동
                // UV.y : X값에 따라 sin 곡선을 따라 이동 + 시간에 따라 위로 이동
                // --> sin의 주기를 10PI로 늘려 더 복잡한 곡선을 만들고, 결과 범위를 -1~1 → -0.5~0.5로 축소한 뒤 시간 오프셋 추가
                vUV.x = (float) _ThreadID.x / (float) (ParticleBufferSize - 1) + (g_time * 0.1f);
                vUV.y = (sin((vUV.x) * 10 * PI)) * 0.5f + (g_time * 0.1f); // sin값을 통해 나올 수 있는 범위를 10PI로 늘리고, 
                
                float3 vNoise = NoiseTex.SampleLevel(g_sam_0, vUV, 0);
                
                float BoxRange = 100.f; // 임의의 범위
                float3 vRandomPos = (float3)0.f;
                
                // 임의의 박스 범위 안으로 들어올 수 있도록 함
                vRandomPos.x = vNoise.x * BoxRange - (BoxRange / 2.f);
                vRandomPos.y = vNoise.y * BoxRange - (BoxRange / 2.f);
                vRandomPos.z = vNoise.z * BoxRange - (BoxRange / 2.f);
                
                Particle.vLocalPos = vRandomPos;
                Particle.vWorldPos = Particle.vLocalPos + ParticleGOPos.xyz;
                Particle.Age = 0.f;
                Particle.Life = 1.5f;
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
      //  Particle.vWorldPos.y += 50.f * g_dt;
        Particle.Age += g_dt;
        if (Particle.Age >= Particle.Life)
        {
            Particle.Active = 0;
        }

    }

}