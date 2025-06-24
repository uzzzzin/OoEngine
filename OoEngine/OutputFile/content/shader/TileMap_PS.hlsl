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
#define TileColRow      g_vec2_2 // (Grid 가로 세로 칸 수)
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

float4 main(VS_OUT _input) : SV_Target
{
    float4 vColor = float4(1.f, 0.f, 1.f, 1.f);
       
    if (g_btex_0)
    {
        // UV를 원하는 타일 칸수만큼 늘림 -> 범위가 넓어져서 텍스쳐가 상대적으로 작아보임
        // 해당 UV의 시작하는 부분에서의 텍스쳐의 크기(비율)만큼만 원하는 타일이기 때문에
        // UV에서 소수부분만이 그 비율에 해당한다.
        // SamplerState-Wrap 을 통해 해당 비율만큼 계속 반복할 수 있다.
        
        
        _input.vUV *= TileColRow; // Grid 칸의 개수만큼 UV 범위를 확장시킴.
        _input.vUV = frac(_input.vUV); // 정수 부분을 제거함.
        //_input.vUV = _input.vUV - floor(_input.vUV);
        
        float2 UVRatio = AtlasTileSize / AtlasResolution; // 전체 해상도에서 타일 한 칸 사이즈의 비율
        float2 UV = _input.vUV * UVRatio; // 다시 범위가 0-1로 줄어들고, 타일하나/전체 의 비율과 UV를 곱함..
        // (아틀라스 전체 크기 중, 타일 하나만 렌더할 수 있도록 범위 조정한 것..)
        
        // 렌더될 타일이 아틀라스의 타일 크기 하나를 기준으로 몇 행 몇 열에 있는지 구함.
        int RowIdx = TileIdx / AtlasMaxColumn;
        int ColumnIdx = TileIdx % AtlasMaxColumn;
        
        // UV의 기준점을 한 칸의 크기 비율 UV에 행과 열을 곱한 값만큼 더해 옮겨준다.
        // UVRatio = 타일 하나의 UV 비율
        UV += float2(UVRatio.x * ColumnIdx, UVRatio.y * RowIdx);
       
        vColor = g_tex_0.Sample(g_sam_1, UV);
    }  
    return vColor;
}