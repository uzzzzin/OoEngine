#include "registerBinding.hlsli"
#include "particle_.hlsli"
// -----------------------------------------
//! Define       
#define Particle ParticleBuffer[_in[0].InstID]
// -----------------------------------------

[maxvertexcount(12)]
void main(point VS_PARTICLE_OUT _in[1], inout TriangleStream<GS_PARTICLE_OUT> _outStream)
{
    GS_PARTICLE_OUT output[4] = { (GS_PARTICLE_OUT) 0.f, (GS_PARTICLE_OUT) 0.f, (GS_PARTICLE_OUT) 0.f, (GS_PARTICLE_OUT) 0.f };
    GS_PARTICLE_OUT output_cross[4] = { (GS_PARTICLE_OUT) 0.f, (GS_PARTICLE_OUT) 0.f, (GS_PARTICLE_OUT) 0.f, (GS_PARTICLE_OUT) 0.f };
    
    // 의도 : 파티클 비활성화 상태일 때, GS에서 정점을 없애기 위함. (PS에서 보다 빠르게 렌더링 멈출 수 있음.)
    
    // 정점을 넘기지 않음. -> 렌더링 파이프라인이 끊기지 않음. 
    // -> 원래는 오류. (PS가 활성화된 상태인데, )래스터라이저가 SV_Position을 못 받았기 때문.
    // 그치만 조건문에 의해 SV_Position을 넘길 수 있다면 -> GPU는 정점이 나올 수도 있다고 판단해 오류가 아님으로 인정.
    
    // 의도 : 빌보드
    // Point Mesh를 이용해 RectMesh로 분할. -> ViewSpace에서 정점 확장해서 자연스럽게 빌보드 처리되도록.
    
    if (false == Particle.Active)
    {
        return;
    }
    
    float4 vViewPos = mul(float4(Particle.vWorldPos.xyz, 1.f), g_matView); // view
    
    // ViewSpace 에서 4개로 분할
    // 0 -- 1
    // | \  |
    // 3 -- 2    

    output[0].vPosition = float4(-Particle.vWorldCurScale.x * 0.5f, Particle.vWorldCurScale.y * 0.5, 0.f, 0.f);
    output[1].vPosition = float4(Particle.vWorldCurScale.x * 0.5f, Particle.vWorldCurScale.y * 0.5, 0.f, 0.f);
    output[2].vPosition = float4(Particle.vWorldCurScale.x * 0.5f, -Particle.vWorldCurScale.y * 0.5, 0.f, 0.f);
    output[3].vPosition = float4(-Particle.vWorldCurScale.x * 0.5f, -Particle.vWorldCurScale.y * 0.5, 0.f, 0.f);
    
    // 파티클 속도 정렬 기능을 켰을 때
    if(ParticleModule[0].VelocityAlignment)
    {
        // 파티클을 크로스 형태로 보이기 위해 추가 정점은 Y,Z 좌표를 바꾸어준다.
        output_cross[0].vPosition = float4(-Particle.vWorldCurScale.x * 0.5f, 0.f, Particle.vWorldCurScale.y * 0.5, 0.f);
        output_cross[1].vPosition = float4(Particle.vWorldCurScale.x * 0.5f, 0.f, Particle.vWorldCurScale.y * 0.5, 0.f);
        output_cross[2].vPosition = float4(Particle.vWorldCurScale.x * 0.5f, 0.f, -Particle.vWorldCurScale.y * 0.5, 0.f);
        output_cross[3].vPosition = float4(-Particle.vWorldCurScale.x * 0.5f, 0.f, -Particle.vWorldCurScale.y * 0.5, 0.f);
        
        // ViewSpace 기준이기 때문에, ViewSpace에 파티클의 속도 방향을 적용시킨다.
        float3 Right = normalize(mul(float4(Particle.vVelocity, 0.f), g_matView).xyz);
        float3 Front = normalize(cross(Right, float3(0.f, 1.f, 0.f)));
        float3 Up = normalize(cross(Right, Front));
        
        float3x3 vRotation = 
            { 
                Right,
                Front,
                Up
            };

        // 만들어진 회전 행렬을 정점에 적용한다.
        for (int i = 0; i < 4; ++i)
        {
            output[i].vPosition.xyz = mul(output[i].vPosition.xyz, vRotation);
            output_cross[i].vPosition.xyz = mul(output_cross[i].vPosition.xyz, vRotation);
        }

    }
  
    // 회전까지 적용한 정점을 viewPos 기준으로 이동시켜준다.
    for (int i = 0; i < 4; ++i)
    {
        output[i].vPosition += vViewPos;
        output[i].vPosition = mul(output[i].vPosition, g_matProj); // proj
    }
    
    output[0].vUV = float2(0.f, 0.f);
    output[1].vUV = float2(1.f, 0.f);
    output[2].vUV = float2(1.f, 1.f);
    output[3].vUV = float2(0.f, 1.f);
    
    output[0].InstID = output[1].InstID = output[2].InstID = output[3].InstID = _in[0].InstID;
    
    // 정점의 인덱스를 지정해서 넣어줌. (= IndexBuffer..?)
    _outStream.Append(output[0]);
    _outStream.Append(output[1]);
    _outStream.Append(output[2]);
    _outStream.RestartStrip();

    _outStream.Append(output[0]);
    _outStream.Append(output[2]);
    _outStream.Append(output[3]);
    _outStream.RestartStrip();
    
    
    if(ParticleModule[0].VelocityAlignment)
    {
        for (int i = 0; i < 4; ++i)
        {
            output_cross[i].vPosition += vViewPos;
            output_cross[i].vPosition = mul(output_cross[i].vPosition, g_matProj);
        }
    
        output_cross[0].vUV = float2(0.f, 0.f);
        output_cross[1].vUV = float2(1.f, 0.f);
        output_cross[2].vUV = float2(1.f, 1.f);
        output_cross[3].vUV = float2(0.f, 1.f);
    
        output_cross[0].InstID = output_cross[1].InstID = output_cross[2].InstID = output_cross[3].InstID = _in[0].InstID;
    
        _outStream.Append(output_cross[0]);
        _outStream.Append(output_cross[1]);
        _outStream.Append(output_cross[2]);
        _outStream.RestartStrip();

        _outStream.Append(output_cross[0]);
        _outStream.Append(output_cross[2]);
        _outStream.Append(output_cross[3]);
        _outStream.RestartStrip();
    }
    
    return;
}