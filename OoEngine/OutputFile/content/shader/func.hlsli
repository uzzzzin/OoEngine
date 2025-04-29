#ifndef FUNC
#define FUNC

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
        
        if (dist < g_Light2DBuffer[_lightIdx].fRadius) // 위에서 구한 거리와 광원의 빛이 닿을 거리를 비교해요
        {
            vLightPow = g_Light2DBuffer[_lightIdx].vColor.rgb;
        }
    }
    else // Spot Light
    {
        
    }
   
    return vLightPow;
}

#endif