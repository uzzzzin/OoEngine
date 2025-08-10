#include "registerBinding.hlsli"
#include "func.hlsli"
// -----------------------------------------
//! Define    
#define Particle CS_ParticleBuffer[_ThreadID.x]
#define ParticleBufferSize g_int_0
#define SpawnCount SpawnCountBuffer[0].spawnCount
#define ParticleGOPos g_vec4_0

#define Module_Spawn ParticleModule[0].enabled[0]
#define Module_SpawnBurst ParticleModule[0].enabled[1]
#define Module_AddVelocity ParticleModule[0].enabled[2]
#define Module_Scale ParticleModule[0].enabled[3]
#define Module_Drag ParticleModule[0].enabled[4]
#define Module_NoiseForce ParticleModule[0].enabled[5]
#define Module_Render ParticleModule[0].enabled[6]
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
        if (Module_Spawn || Module_SpawnBurst) // Spawn Module, SpawnBurst Module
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
                    float NormalizedThreadID = (float) _ThreadID.x / (float) (ParticleBufferSize - 1); // 각 쓰레드 ID를 전체 파티클 개수로 나눠 0-1로 정규화된 쓰레드ID 값을 얻음
   
                    float3 vRandom = GetRandom(NoiseTex, NormalizedThreadID); // NoiseTexture로 랜덤값 받아오기
                    float3 vRandom1 = GetRandom(NoiseTex, (float) (_ThreadID.x + 1) / (float) (ParticleBufferSize - 1)); // NormalizedThreadID를 조금 변형
                    float3 vRandom2 = GetRandom(NoiseTex, (float) (_ThreadID.x + 2) / (float) (ParticleBufferSize - 1)); // NormalizedThreadID를 조금 변형
                    
                    float3 vSpawnPos = (float3) 0.f;
                
                    //float BoxRange = 90.f; // 임의의 범위
                    if (0 == ParticleModule[0].SpawnRangeShape) // 0 : Box
                    {
                        //TODO: SpawnBlockRangeShapeScale크기의 Box만큼을 제외하고 Particle Spawn 될 수 있도록 추후 변경
                        // 박스 범위 안으로 들어올 수 있도록 함
                        vSpawnPos.x = vRandom.x * ParticleModule[0].SpawnRangeShapeScale.x - (ParticleModule[0].SpawnRangeShapeScale.x / 2.f);
                        vSpawnPos.y = vRandom.y * ParticleModule[0].SpawnRangeShapeScale.y - (ParticleModule[0].SpawnRangeShapeScale.y / 2.f);
                        vSpawnPos.z = vRandom.z * ParticleModule[0].SpawnRangeShapeScale.z - (ParticleModule[0].SpawnRangeShapeScale.z / 2.f);
                    }
                    else if (1 == ParticleModule[0].SpawnRangeShape) // 1 : Sphere
                    {
                        //float radius = ParticleModule[0].SpawnRangeShapeScale.x;
                        //float3 dir = normalize(vRandom2 - 0.5); // -0.5해서 원점으로 기준을 옮김.
                        //float r = radius * pow(vRandom2.x, 1.f / 3.f); // 균일한 원형 분포를 위해 세제곱근 적용
                        //vSpawnPos = dir * r; // 방향 * 크기
                        
                        float radius = ParticleModule[0].SpawnRangeShapeScale.x;
                        float blockRadius = ParticleModule[0].SpawnBlockRangeShapeScale.x;
                        float aliveRange = radius - blockRadius;
                            
                        float3 dir = normalize(vRandom2 - 0.5); 
                        float r = aliveRange * pow(vRandom2.x, 1.f / 3.f); 
                        vSpawnPos = dir * r + dir * blockRadius;
                    }
                    
                    // Add Velocity Module
                    Particle.vVelocity = (float4) 0.f;
                    if (Module_AddVelocity)
                    {
                        float speed = ParticleModule[0].AddMinSpeed + (ParticleModule[0].AddMaxSpeed - ParticleModule[0].AddMinSpeed) * vRandom2.x;
                        
                        if (0 == ParticleModule[0].AddVelocityType) // Random
                        {
                            Particle.vVelocity = normalize(vRandom - 0.5f) * speed;
                        }
                        else if (1 == ParticleModule[0].AddVelocityType) // FromCenter
                        {
                            Particle.vVelocity = normalize(vSpawnPos) * speed;
                        }
                        else if (2 == ParticleModule[0].AddVelocityType) // ToCenter
                        {
                            Particle.vVelocity = -normalize(vSpawnPos) * speed;
                        }
                        else // 3 == (ParticleModule[0].AddVelocityType) FixedDir
                        {
                            Particle.vVelocity = normalize(ParticleModule[0].AddVelocityFixedDir) * speed;
                        }
                    }

                    Particle.vLocalPos = vSpawnPos;
                    Particle.vWorldPos = Particle.vLocalPos + ParticleGOPos.xyz;
                    Particle.vWorldInitScale = (ParticleModule[0].MaxSpawnScale - ParticleModule[0].MinSpawnScale) * vRandom.y + ParticleModule[0].MinSpawnScale;
                    Particle.vColor = ParticleModule[0].SpawnColor;
                    Particle.Age = 0.f;
                    Particle.Mass = 1.f;
                    Particle.NormalizedAge = 0.f;
                    Particle.Life = (ParticleModule[0].MaxLife - ParticleModule[0].MinLife) * vRandom1.z + ParticleModule[0].MinLife;
                    Particle.Active = 1;
                    Particle.NoiseForceAccTime = 0.f;
                    Particle.NoiseForceDir = normalize(GetRandom(NoiseTex, NormalizedThreadID) - 0.5f); // 랜덤 방향 미리 지정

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
    }
    else// true == Particle.Active --> tick돌아야 함
    {
        Particle.vForce = float3(0.f, 0.f, 0.f);
        
        // NoiseForce 모듈 적용
        if(Module_NoiseForce)
        {
            if (Particle.NoiseForceAccTime >= ParticleModule[0].NoiseForceInterval)
            {
                // 넘친 DT를 살림.
                Particle.NoiseForceAccTime -= ParticleModule[0].NoiseForceInterval;
                
                // 일정 시간마다 NoiseForce의 방향을 랜덤하게 구함
                float NormalizedThreadID = (float) _ThreadID.x / (float) (ParticleBufferSize - 1); // 각 쓰레드 ID를 전체 파티클 개수로 나눠 0-1로 정규화된 쓰레드ID 값을 얻음
                float3 Random = GetRandom(NoiseTex, NormalizedThreadID);
                float3 Dir = normalize(Random - 0.5f);                
                Particle.NoiseForceDir = Dir;
            }

            // 파티클에 힘 적용
            Particle.vForce += Particle.NoiseForceDir * ParticleModule[0].NoiseForcePower;
            Particle.NoiseForceAccTime += g_dt;
        }
        
        // 힘에 따른 가속도 계산, 속도에 붙이기
        float3 vAccel = Particle.vForce / Particle.Mass; // A=F/M     
        Particle.vVelocity += vAccel * g_dt;
        
        // 파티클 SpaceType에 따른 위치 계산
        // Add Velocity 모듈 적용
        if (0 == ParticleModule[0].SpaceType)
        {
            // 0 : LocalSpace
            // Add_Velocity 모듈 적용한 값이 LocalPos.
            Particle.vLocalPos += Particle.vVelocity * g_dt;
            
            // WorldPos는 본체 GO의 Position을 더해 GO를 따라다닐 수 있도록 함.
            Particle.vWorldPos = ParticleGOPos.xyz + Particle.vLocalPos;
        }
        else
        {
             // 1 : WorldSpace
            // Add_Velocity 모듈 적용한 값이 그냥 WorldPos.
            Particle.vWorldPos += Particle.vVelocity * g_dt;
        }
             
        // Scale 모듈 적용
        Particle.vWorldCurScale = Particle.vWorldInitScale;
        if (Module_Scale)
        {
            Particle.vWorldCurScale = ((ParticleModule[0].EndScale - ParticleModule[0].StartScale) * Particle.NormalizedAge + ParticleModule[0].StartScale) * Particle.vWorldInitScale;
        }
        
        // Drag 모듈 적용
        if (Module_Drag)
        {    
            if(ParticleModule[0].EndNormalizedAge > Particle.NormalizedAge)
            {
                // 현재 속도로부터 목표 속도(LimitSpeed)까지,
                // 남은 정규화 Age(0~1) 구간 동안 변화해야 하는 속도 비율(기울기) 계산 (증분 방식)
                float speedPerAge = (ParticleModule[0].LimitSpeed - length(Particle.vVelocity)) / // (목적 속력 - 현재 속력) / (목적 NA - 현재 NA)
                                    (ParticleModule[0].EndNormalizedAge - Particle.NormalizedAge);
            
                // 이번 프레임이 차지하는 정규화 Age 증가량(ΔAge) 계산
                float normalizedDT = g_dt / Particle.Life;
            
                // 현재 속도에서 이번 프레임 변화량(기울기 × ΔAge)만큼 더하여 새 속도 계산
                float newSpeed = length(Particle.vVelocity) + (speedPerAge * normalizedDT);
            
                Particle.vVelocity = normalize(Particle.vVelocity) * newSpeed; // 갱신된 속도로 변경
            }
            else
            {
                if (length(Particle.vVelocity) > ParticleModule[0].LimitSpeed) 
                {
                    // 현재 속력이 limit보다 길다면, 강제로 속도 찍어 누르기
                    Particle.vVelocity = normalize(Particle.vVelocity) * ParticleModule[0].LimitSpeed;
                }
            }
        }
        
        if (Module_Render)
        {
            // Spawn 색상과 End 색상의 차를 NormalizedAge의 비율만큼만 기존 Spawn 색상에 더함.
            Particle.vColor.rgb = (ParticleModule[0].EndColor - ParticleModule[0].SpawnColor.rgb)
                                    * Particle.NormalizedAge + ParticleModule[0].SpawnColor.rgb;
            
            if (ParticleModule[0].AlphaFade)
            {
                // Particle의 현재와 시작할 때의 NormalizedAge를 빼고, AlphaFade가 진행되는 기간?만큼을 나누어 줌. 이 값을 전체에서 뺌.
                Particle.vColor.a = saturate(1 - (Particle.NormalizedAge - ParticleModule[0].AlphaFadeStartNormalizedAge)
                                                / (1 - ParticleModule[0].AlphaFadeStartNormalizedAge));
            }
        }
  
        Particle.Age += g_dt;
        Particle.NormalizedAge = Particle.Age / Particle.Life;
        if (Particle.Age >= Particle.Life)
        {
            Particle.Active = 0;
        }

    }

}