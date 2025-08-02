#ifndef FUNC
#define FUNC

#define PI 3.1415926535f

#include "registerBinding.hlsli"

float3 CalculateLight2D(int _lightIdx, float3 _worldPos)
{
    float3 vLightPow = float3(0.f, 0.f, 0.f);
    
    if (0 == g_Light2DBuffer[_lightIdx].LightType) // Directional Light
    {
        vLightPow = g_Light2DBuffer[_lightIdx].vAmbient.rgb + g_Light2DBuffer[_lightIdx].vColor.rgb;
    }
    else if (1 == g_Light2DBuffer[_lightIdx].LightType) // Point Light
    {
        float dist = distance(g_Light2DBuffer[_lightIdx].vWorldPos.xy, _worldPos.xy); // 현재 PS에 들어온 GO와 광원의 거리
        
        //float attenu = 1 - saturate(dist / g_Light2DBuffer[_lightIdx].fRadius); // 광원 범위에 비례한 감쇠 비율
        //float attenu = cos(lerp(0, PI / 2, dist / g_Light2DBuffer[_lightIdx].fRadius)); // 위에서 구한 비율에 cos을 적용.
        float attenu = 1-smoothstep(0, 1, dist / g_Light2DBuffer[_lightIdx].fRadius); // smoothstep을 이용한 감쇠 비율   
        
        if (dist < g_Light2DBuffer[_lightIdx].fRadius) // 위에서 구한 거리와 광원의 빛이 닿을 거리를 비교해요
        {
            vLightPow = g_Light2DBuffer[_lightIdx].vColor.rgb * attenu;
        }
    }
    else // Spot Light
    {
        
    }
   
    return vLightPow;
}

// 텍스쳐가 바인딩 되었는지 확인하는 함수
int IsBinding(in Texture2D _texture) // 성능이 비교적 좋지 않아 테스트 용 함수임.
{
    uint width = 0;
    uint height = 0;
    _texture.GetDimensions(width, height); 
    // width, height 변수에 해당 픽셀에 바인딩된 텍스쳐의 실제 크기 값이 들어감.
    // 하나라도 0이라면 텍스쳐는 없다고 판단. 
    if ((0 != width) && (0 != height))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

float3 GetRandom(in Texture2D _NoiseTex, float _NormalizedThreadID) // NoiseTexture, 0-1 사이로 정규화 된 ThreadID
{
    // 쓰레드 별로 Random값을 추출할 수 있음.
    
    float2 vUV = (float2) 0.f;             
    // UV.x : NormalizedThreadID를 통해 균일하고 쓰레드 별로 다른 랜덤 값 추출 가능 + 시간에 따라 우측으로 조금씩 이동
    // UV.y : X값에 따라 sin 곡선을 따라 이동 + 시간에 따라 위로 이동
    // --> sin의 주기를 10PI로 늘려 더 복잡한 곡선을 만들고, 결과 범위를 -1~1 → -0.5~0.5로 축소한 뒤 시간 오프셋 추가
    vUV.x = _NormalizedThreadID + (g_time * 0.1f);
    vUV.y = (sin((vUV.x) * 10 * PI)) * 0.5f + (g_time * 0.1f); // sin값을 통해 나올 수 있는 범위를 10PI로 늘리고, 
                
    float3 vRandom = NoiseTex.SampleLevel(g_sam_0, vUV, 0).xyz;  
    return vRandom;
}


#endif