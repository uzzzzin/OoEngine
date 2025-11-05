#include "registerBinding.hlsli"

// -----------------------------------------
//! TileMap Material Parameter       
// -----------------------------------------
// TEX_0 : Tile Atlas Texture
// VEC2_0 : Atlas Texture Resolution
// VEC2_1 : Atlas Tile Size
// INT_0 : Atlas Max Column (Column 개수)
// INT_1 : Atlas Max Row (Row 개수)
// INT_2 : Tile Idx
#define AtlasResolution g_vec2_0
#define AtlasTileSize   g_vec2_1
#define AtlasMaxColumn  g_int_0
#define AtlasMaxRow     g_int_1
#define TileIdx         g_int_2
#define IsCaptureMode   g_int_3
#define TileColRow      g_vec2_2
// -----------------------------------------

struct VS_IN
{
    float3 vPos : POSITION;
    float2 vUV : TEXCOORD;
};

struct VS_OUT
{
    float4 vPosition : SV_Position;
    float2 vUV : TEXCOORD;
};

VS_OUT main(VS_IN _input)
{
    VS_OUT output = (VS_OUT)0.f;
    
    if (IsCaptureMode)
    {
        output.vPosition = float4(float3(_input.vPos * 2.f), 1.f);
    }
    else
    {
        _input.vPos.xy += float2(0.5f, -0.5f); // 오브젝트의 렌더 시작을 오브젝트의 중심이 아닌 좌상단으로 변경
        output.vPosition = mul(float4(_input.vPos, 1.f), g_matWVP);
    }
    
    output.vUV = _input.vUV;  
    return output;
}