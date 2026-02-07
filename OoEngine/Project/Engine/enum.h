#pragma once

enum class DIR_TYPE
{
	RIGHT,
	UP,
	FRONT,
};

enum class ASSET_TYPE
{
	MESH,
	MESHDATA,
	TEXTURE,
	MATERIAL,
	SOUND,
	COMPUTE_SHADER,
	GRAPHICS_SHADER,
	PREFAB,
	FSM,
	END,
};

extern const char* ASSET_TYPE_STRING[(UINT)ASSET_TYPE::END];

enum class COMPONENT_TYPE
{
	TRANSFORM,	// 위치,크기,회전

	COLLIDER2D,	// 2차원 충돌체
	COLLIDER3D, // 3차원 충돌체

	ANIMATOR2D,	// Sprite Animation
	ANIMATOR3D,	// Bone Skinning Animation

	LIGHT2D,	// 2차원 광원
	LIGHT3D,	// 3차원 광원

	CAMERA,		// 카메라 기능

	STATEMACHINE, // 상태 머신
	
	MOVEMENT,	// 2D 움직임

	// Render Component
	MESHRENDER,
	TILEMAP,
	PARTICLESYSTEM,
	SKYBOX,
	DECAL,
	LANDSCAPE,

	END,

	SCRIPT,
};

extern const char* COMPONENT_TYPE_STRING[(UINT)COMPONENT_TYPE::END];

enum class TASK_TYPE
{
	SPAWN_OBJECT,		// Param1 : Layer Number, Param2 : Object Adress
	DELETE_OBJECT,		// Param1 : Object Address

	// 현재 : Collider2D->Deactive() --> 충돌체 비활성화 요청 TASK->WILL_DEACTIVE
	// WILL_DEACTIVE : bWillDeactive == true --> 비활성화 될 예정입니다 (아직 활성화긴 함)
	// DEACTIVE : ㄹㅇ 비활성화가 됩니다
	COLLIDER2D_WILL_DEACTIVE,	// Param1 : Collider2D Address 
	COLLIDER2D_DEACTIVE,		// Param1 : Collider2D Address 

	LEVEL_CHANGE,		// Param1 : Next Level Address, Param2 : Next LEVEL_STATE
	LEVEL_STATE_CHANGE,	// Param1 : Next LEVEL_STATE

	ADD_CHILD,			// Param1 : Parent Object, Param2 : Child Object
	DISCONNECT_PARENT,	// Param1 : Parent Object, Param2 : Child Object

	// 애셋이 메모리에서 해제됨 (삭제!)
	DELETE_ASSET,      // Param 1 : Asset Address

	CHANGE_STATE,		// Param1: Parent Object, Param2: Next State (FSM)
};

enum class LEVEL_STATE
{
	PLAY,
	PAUSE,
	STOP,
};

// Constant Buffer Type
enum class CB_TYPE
{
	TRANSFORM,
	MATERIAL_CONST,
	ANIM2D_DATA,
	GLOBAL_DATA,
	ANIMATION,

	END,
};

// Rasterizer State Type
enum class RS_TYPE
{
	CULL_BACK, // CCW 반시계방향
	CULL_FRONT, // CW 시계방향
	CULL_NONE,
	WIRE_FRAME,

	END,
};

// DepthStencil State Type
enum class DS_TYPE
{
	LESS,				// 작은게 통과						깊이 기록 O
	LESS_EQUAL,			// 작거나 같으면 통과					깊이 기록 O

	GRATER,				// 더 멀면 통과						깊이 기록 O
	GRATER_EQUAL,		// 더 멀거나 같으면 통과				깊이 기록 O

	NO_TEST,			// 깊이 테스트 X 무조건 통과			깊이 기록 O
	NO_WRITE,			// 깊이 테스트 O						깊이 기록 X

	NO_TEST_NO_WRITE,	// 깊이 테스트 X	무조건 통과			깊이 기록 X

	END,
};

// Blend State
// 렌더링 될 때 픽셀 쉐이더의 출력 색상과 현재 렌더 타겟에 있는 색상을 어떻게 결합하여 색을 결정할건지 정하는 설정.
// 픽셀 쉐이더의 출력 값 (Source Blend) 과 현재 렌더타겟에 이미 존재하는 값(Dest Blend)의 비율을 설정하는 것이다.
// RGBA에 블렌드 값을 곱해서 계산됨.
enum class BS_TYPE
{
	DEFAULT,		// SrcBlend = One, DestBlend = Zero
	ALPHA_BLEND,	// SrcBlend = Src의 Alpha, DestBlend = (1-Src의Alpha) 
	ALPHA_TO_COVERAGE,
	ONE_ZERO,		// SrcBlend = One, DestBlend = Zero
	ONE_ONE,		// SrcBlend = One, DestBlend = One
	END,
};

// Domain Shader
enum class SHADER_DOMAIN
{
	DOMAIN_OPAQUE,			// 불투명
	DOMAIN_MASKED,			// 불투명 or 투명 --> 극단적으로 Alpha가 0이거나 1이 으로 처리됨.
	DOMAIN_TRANSPARENT,		// 반투명
	
	DOMAIN_POSTPROCESS,		// 후처리

	DOMAIN_DEBUG,
};

// ScalarParam
enum SCALAR_PARAM
{
	INT_0,
	INT_1,
	INT_2,
	INT_3,

	FLOAT_0,
	FLOAT_1,
	FLOAT_2,
	FLOAT_3,

	VEC2_0,
	VEC2_1,
	VEC2_2,
	VEC2_3,

	VEC4_0,
	VEC4_1,
	VEC4_2,
	VEC4_3,

	MAT_0,
	MAT_1,
	MAT_2,
	MAT_3,
};

using ScalarValueType = std::variant<std::monostate, int, float, Vec2, Vec4, Matrix>;

enum TEX_PARAM
{
	TEX_0,
	TEX_1,
	TEX_2,
	TEX_3,
	TEX_4,
	TEX_5,

	TEXCUBE_0,
	TEXCUBE_1,

	TEXARR_0,
	TEXARR_1,

	END,
};

enum class DEBUG_SHAPE
{
	RECT,
	CIRCLE,
	CROSS,

	CUBE,
	SPHERE,
};

enum class LIGHT_TYPE
{
	DIRECTIONAL,
	POINT,
	SPOT,
};

enum class PARTICLE_MODULE
{
	SPAWN,
	SPAWN_BURST,
	ADD_VELOCITY, // : 입자가 생성 시점에 속도를 일정량 주고 시작하는 모듈
	SCALE, // : 남은 생존 기간(수명)에 따라 Start 크기에서 End 크기로 점점 변하는 모듈
	DRAG, // : 일정 Age까지 감속하는 모듈
	NOISE_FORCE, // : 랜덤한 방향에 힘을 주어 불규칙한 움직임을 주는 모듈
	RENDER,

	END,
};

enum class RENDER_MODE
{
	PLAY,
	EDITOR,
};

enum class LAST_COL_DIR
{
	UP,
	DOWN,
	LEFT,
	RIGHT,
	NONE,
};