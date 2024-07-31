#pragma once

// 정점
struct Vtx
{
	Vec3 vPos;		 // 정점의 좌표
	Vec4 vColor;	 // 정점의 색상 정보
	Vec2 vUV;		 // UV 좌표계 or Texture Coodinate
};

// ==================
// 상수버퍼 Constant Buffer 대응 구조체
// ==================

// CB_TYPE::TRANSFORM
struct tTransformConstBuffer
{
	Vec4	vWorldPos;
	Vec4    vWorldScale;
};

//struct Vector4
//{
//    float x, y, z, w;
//
//    // 기본 생성자
//    Vector4() : x(0), y(0), z(0), w(0) {}
//
//    // Vector3와 w 값을 받아서 초기화하는 생성자
//    Vector4(const Vector3& vec3, float wValue) : x(vec3.x), y(vec3.y), z(vec3.z), w(wValue) {}
//
//    // Vector3를 Vector4로 변환하는 operator
//    Vector4& operator=(const Vector3& vec3)
//    {
//        x = vec3.x;
//        y = vec3.y;
//        z = vec3.z;
//        w = 1.0f; // 기본적으로 w를 1.0f로 설정
//        return *this;
//    }
//
//    // Vector3와 w 값을 받아서 초기화하는 operator
//    Vector4& operator=(const std::pair<Vector3, float>& vec3_w)
//    {
//        x = vec3_w.first.x;
//        y = vec3_w.first.y;
//        z = vec3_w.first.z;
//        w = vec3_w.second;
//        return *this;
//    }
//};
