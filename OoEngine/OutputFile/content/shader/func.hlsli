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

#endif