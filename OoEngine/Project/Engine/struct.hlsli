#ifndef STRUCT
#define STRUCT

struct tLightInfo
{
    float4 vColor; // 빛의 색상	- 광원의 순수 색상
    float4 vSpecular; // 반사광	- 광원이 물체 표면에 반사된 색상
    float4 vAmbient; // 환경광(주변광) - 광원에 의해서 보장되는 최소한의 빛

    float3 vWorldPos; // 광원의 위치
    float3 vWorldDir; // 광원이 향하는 방향
    
    float fRadius; // 광원의 영향 반경, 거리 정보
    float fAngle; // 광원의 범위 각도

    int LightType; // 광원 타입 (0 : Directional, 1 : Point, 2 : Spot)

    float3 vPadding;
};

struct tTileInfo
{
    int     renderTileIdx;
    float3  vPadding;
};

struct tParticle
{
    float3 vLocalPos;
    float3 vWorldPos; // 위치
    float3 vWorldInitScale; // 초기 크기
    float3 vWorldCurScale; // 현재 크기
    float3 vWorldRotation; // 회전값

    float3 vVelocity; // 속도
    float3 vForce; // 힘
    float4 vColor; // 색상

    float Mass; // 질량
    float Age; // 현재 나이 (얼마나 살아왔는지)
    float NormalizedAge; // 정규화된 나이(비율?)
    float Life; // 수명
    int Active; // 활성화, 비활성화 여부
    
    float3 NoiseForceDir; // NoiseForce를 줄 랜덤 방향값
    float NoiseForceAccTime; // NoiseForce 시간(텀)에 도달할 때 까지의 누적 시간

    int padding[2];
};

struct tSpawnCount
{
    int spawnCount;
    uint3 padding;
};

// 파티클에게 적용할 Module
struct tParticleModule
{
	// SPAWN
    uint SpawnRate; // 초당 생성 개수

    float4 SpawnColor; // 스폰될 때의 색깔

    float4 MinSpawnScale; // 스폰될 때의 최소 크기
    float4 MaxSpawnScale; // 스폰될 떄의 최대 크기
	
    float MinLife; // 최소 수명
    float MaxLife; // 최대 수명
    
    uint SpawnRangeShape; // Block Shape도 동일, 0 : Box, 1 : Sphere
    float3 SpawnRangeShapeScale; // Box : side, Sphere : radius
    float3 SpawnBlockRangeShapeScale; // Box : side, Sphere : radius
    
    uint SpaceType; // 0 : Local Space, 1 : World Space

	// SPAWN_BURST
    uint SpawnBurstCount;
    uint SpawnBurstRepeat; // 반복할건지 말건지
    float SpawnBurstInterval; // 반복한다면, 주기
    
    // ADD_VELOCITY
    uint AddVelocityType; // 0 : Random, 1 : FromCenter, 2 : ToCenter, 3 : Fixed
    float3 AddVelocityFixedDir; // Type-Fixed
    float AddMinSpeed; // 초기에 적용할 속력의 최소
    float AddMaxSpeed; // 초기에 적용할 속력의 최대
    
    // SCALE
    float StartScale; // 초기 크기의 비율값(배수)
    float EndScale; // 소멸할 때 크기의 비율값(배수)
    
    // DRAG
    float EndNormalizedAge; // 감속이 끝나는 시점의 Normalized Age
    float LimitSpeed; // 감속이 끝나는 시점의 Speed
    
    // NOISE_FORCE
    float NoiseForceInterval; // NoiseForce 힘을 주는 간격(텀)
    float NoiseForcePower; // NoiseForce 힘을 얼마나 줄건지

    // RENDER
    float3 EndColor; // 소멸 시점의 컬러
    
    uint AlphaFade; // 0 : OFF, 1 : Normalized Age를 기준으로 한 Alpha값 FadeOut
    float AlphaFadeStartNormalizedAge; // FadeOut이 시작하는 시점의 Normalized Age
    
    uint VelocityAlignment; // 0 : OFF, 1 : ON, 속도 방향으로 회전을 시켜 움직이는 기능

	// Module ON,OFF 기능 담음
    int enabled[7];
    
    int padding;
};
#endif