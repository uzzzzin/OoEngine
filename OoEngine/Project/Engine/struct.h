#pragma once

// 정점
struct Vtx
{
	Vec3 vPos;		 // 정점의 좌표
	Vec4 vColor;	 // 정점의 색상 정보
	Vec2 vUV;		 // UV 좌표계 or Texture Coodinate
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