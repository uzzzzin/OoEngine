#pragma once
#include "Anim2DEditorPanel.h"
class Anim2DAtlasBrowser :
    public Anim2DEditorPanel
{
private:
    Ptr<CTexture> m_SelectedAtlasTex; // 선택된 아틀라스 텍스쳐

    float m_DefaultScale; // 아틀라스 기본 스케일 (텍스쳐 기본 가로값)
    float m_ZoomScale; // 아틀라스 줌 스케일

    Vec2 m_AtlasTopLeft; // 아틀라스 좌상단 좌표
    Vec2 m_AtlasDownRight; // 아틀라스 우하단 좌표

    float m_AtlasRenderWidth; // 아틀라스 텍스쳐가 Panel에서 렌더되는 크기 width
    float m_AtlasRenderHeight; // 아틀라스 텍스쳐가 Panel에서 렌더되는 크기 Height

    int tempGridSize[2]; // ui에서 input을 받는 임시 배열
    int GridX; // 아틀라스 텍스쳐에서 칸 수를 나눌 때의 세로 개수
    int GridY; // 아틀라스 텍스쳐에서 칸 수를 나눌 때의 가로 개수

    int m_ClickedCellIdx; // 아틀라스 텍스쳐에서 현재! 클릭한 조각의 인덱스, -1이면 무효된 상태라는 뜻
    vector<int> m_vecClickedCellIdx; // 클릭한 조각들의 인덱스 모음 --> 순서대로 애님이 될 거시예요

    vector<bool> bWarnArr;       // 경고 text 띄울 스위치 bool vector
    vector<string> WarnMsgArr;   // 위 벡터에 대응하는 메시지 string vector

public:
    const vector<int>& GetVecClickedCellIdx() { return m_vecClickedCellIdx; }
    const Ptr<CTexture>& GetSelectedAtlasTex() { return m_SelectedAtlasTex; }

    int GetGridX() { return GridX; }
    int GetGridY() { return GridY; }

public:
    void ResetAtlasBrowser(); // Grid 세팅 초기화 시 해야 할 것들이 담긴 함수
    void GetAtlasTexFromFileDialog(); // 파일탐색기 열어서 텍스쳐 단일 선택

    int GetClickedCellIndex(); // 아틀라스 텍스쳐에서 선택한 셀의 인덱스를 반환하는 함수
    void FillClickedCellRect(int _idx); // 인자로 들어온 인덱스에 해당하는 셀을 사각형으로 채우는 함수
public:
    virtual void render_tick() override;

public:
    Anim2DAtlasBrowser();
    ~Anim2DAtlasBrowser();
};

