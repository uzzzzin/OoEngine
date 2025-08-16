#pragma once

// 정점
struct Vtx
{
	Vec3 vPos;		 // 정점의 좌표
	Vec4 vColor;	 // 정점의 색상 정보
	Vec2 vUV;		 // UV 좌표계 or Texture Coordinate
};

struct tDebugShapeInfo
{
	DEBUG_SHAPE	eShape;

	Vec3		vWorldPos;
	Vec3		vWorldScale;
	Vec3		vWorldRot;
	Matrix		matWorld;

	Vec3		vColor;
	float		fLifeTime;
	float		fDuration;
	bool		bDepthTest;
};

// ==================
// 상수버퍼 Constant Buffer 대응 구조체
// ==================

// CB_TYPE::TRANSFORM
struct tTransformConstBuffer
{
	Matrix	matWorld;
	Matrix	matWorldInv;

	Matrix	matView;
	Matrix	matViewInv;

	Matrix	matProj;
	Matrix	matProjInv;

	Matrix	matWV;
	Matrix	matWVP;
};

extern tTransformConstBuffer g_Transform;

// CB_TYPE::MATERIAL_CONST
struct tMaterialConstBuffer
{
	int iArr[4];
	float fArr[4];
	Vec2 v2Arr[4];
	Vec4 v4Arr[4];
	Matrix matArr[4];

	int	bTex[TEX_PARAM::END]; // bool

	int iPadding[2];
};

// CB_TYPE::ANIM2D_DATA
struct tAnimData2D
{
	Vec2 vSlizeSize;
	Vec2 vLeftTop;
	Vec2 vOffset;
	int  UseAnim2D; // true 1, false 0
	int	 iPadding;
};

// CB_TYPE::GLOBAL_DATA
struct tGlobalData
{
	Vec2	g_RenderResolution;	// 렌더링 해상도
	float	g_dt;				// Delta Time
	float   g_dt_engine;        // Engine Delta Time
	float	g_time;				// 누적 시간
	float	g_time_engine;		// 누적 시간 엔진용
	int		g_Light2DCount;		// 2D 광원 개수
	int		g_Light3DCount;		// 3D 광원 개수
};
extern tGlobalData g_GlobalData;

// ==================
// Structured Buffer
// ==================

struct tLightInfo
{
	Vec4	vColor;		// 빛의 색상	- 광원의 순수 색상
	Vec4	vSpecular;	// 반사광	- 광원이 물체 표면에 반사된 색상(빛으로 발생하는 반사광의 밝기)
	Vec4	vAmbient;	// 환경광(주변광) - 광원에 의해서 보장되는 최소한의 빛(빛으로 발생하는 최소한의 밝기)(아무리 어두워도 이정도는 보장하겠다)

	Vec3	vWorldPos;	// 광원의 위치
	Vec3	vWorldDir;	// 광원이 향하는 방향

	float	fRadius;	// 광원의 영향 반경, 거리 정보
	float	fAngle;		// 광원의 범위 각도

	int		LightType;	// 광원 타입

	Vec3	vPadding;
};


struct tTileInfo //TODO 사이즈 조정 필요함
{
	UINT renderTileIdx; // 아틀라스의 몇번째 인덱스 부분을 렌더할건지
	Vec3 vPadding;
};

// 입자 하나가 가져야 할 정보
struct tParticle
{
	Vec3    vLocalPos;
	Vec3	vWorldPos;		// 위치
	Vec3	vWorldInitScale;// 초기 크기
	Vec3	vWorldCurScale; // 현재 크기
	Vec3	vWorldRotation;	// 회전값

	Vec3	vVelocity;		// 속도
	Vec3	vForce;			// 힘
	Vec4	vColor;			// 색상

	float	Mass;			// 질량
	float	Age;			// 현재 나이 (얼마나 살아왔는지)
	float	NormalizedAge;  // 정규화된 나이(비율?)
	float	Life;			// 수명
	int		Active;			// 활성화, 비활성화 여부

	Vec3	NoiseForceDir; // NoiseForce를 줄 랜덤 방향값
	float   NoiseForceAccTime; // NoiseForce 시간(텀)에 도달할 때 까지의 누적 시간

	int		padding[2];
};

// 파티클에게 적용할 Module
struct tParticleModule
{
	// SPAWN
	UINT SpawnRate;  // 초당 파티클 생성 개수 Spawn Per Second

	Vec4 SpawnColor; // 스폰될 때의 색깔

	Vec4 MinSpawnScale; // 스폰될 때의 최소 크기
	Vec4 MaxSpawnScale; // 스폰될 떄의 최대 크기
	
	float MinLife; // 최소 수명
	float MaxLife; // 최대 수명

	UINT SpawnRangeShape; // 0 : Box, 1 : Sphere, Block Shape도 동일
	Vec3 SpawnRangeShapeScale; // Box : side, Sphere : radius
	Vec3 SpawnBlockRangeShapeScale; // Box : side, Sphere : radius

	UINT SpaceType; // 0 : Local Space(GO따라감), 1 : World Space

	// SPAWN_BURST
	UINT SpawnBurstCount; // 한 번에 몇 개를 뿜을건지
	UINT SpawnBurstRepeat; // 반복할건지 말건지
	float SpawnBurstInterval; // 반복한다면, 주기

	// ADD_VELOCITY
	UINT AddVelocityType; // 0 : Random, 1 : FromCenter, 2 : ToCenter, 3 : Fixed
	Vec3 AddVelocityFixedDir; // Type-Fixed
	float AddMinSpeed; // 초기에 적용할 속력의 최소
	float AddMaxSpeed; // 초기에 적용할 속력의 최대

	// SCALE
	float StartScale; // 초기 크기의 비율값(배수)
	float EndScale; // 소멸할 때 크기의 비율값(배수)

	// DRAG
	float EndNormalizedAge; // 감속이 끝나는 시점의 Normalized Age, 값이 작을 수록 빠른 limit
	float LimitSpeed; // 감속이 끝나는 시점의 Speed

	// NOISE_FORCE
	float NoiseForceInterval; // NoiseForce를 변경하는 시간 간격(텀)
	float NoiseForcePower; // NoiseForce 힘을 얼마나 줄건지

	// RENDER
	Vec3 EndColor; // 소멸 시점의 컬러

	UINT AlphaFade;  // 0 : OFF, 1 : Normalized Age를 기준으로 한 Alpha값 FadeOut
	float AlphaFadeStartNormalizedAge; // FadeOut이 시작하는 시점의 Normalized Age

	UINT VelocityAlignment; // 0 : OFF, 1 : ON, 속도 방향으로 회전을 시켜 움직이는 기능

	// Module ON,OFF 기능 담음
	int enabled[(UINT)PARTICLE_MODULE::END]; // 7

	int padding;
};