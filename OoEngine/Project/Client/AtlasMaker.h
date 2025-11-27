#pragma once
#include "EditorUI.h"
class AtlasMaker :
    public EditorUI
{
private:

    // UI Setting
    int startOffset;
    int nextItemWidth;
    int WindowFullSizeX; // Full UI X 길이

    int XCount; // 만들어지는 아틀라스 텍스쳐의 가로에 몇 개의 텍스쳐가 배치될 지
    int YCount; // 만들어질 아틀라스 텍스쳐의 Y축 개수(row) (자동 배정)
    Vec2 MaxSize; // 선택된 텍스쳐들 중 제일 큰 텍스쳐의 해상도 -> 해당 수치를 아틀라스 텍스쳐 한 칸의 크기로 지정

    Vec2 m_AtlasTopLeft; // 아틀라스 텍스쳐가 렌더되는 좌표?의 TopLeft
    Vec2 m_AtlasDownRight; // 아틀라스 텍스쳐가 렌더되는 좌표?의 DownRight
    vector<Ptr<CTexture>> m_vecTex; // 파일탐색기에서 선택된 텍스쳐들

<<<<<<< HEAD
=======
    wstring fileName; // 만들어질 결과물의 파일명

    Ptr<CTexture> m_AtlasTex; // 결과물 아틀라스 텍스쳐

>>>>>>> develop
public:
    void GetAtlasSourceFromFileDialog(); // 파일탐색기 열어서 텍스쳐 다중 선택

public:
    virtual void render_tick();
    virtual void DeActivate();

public:
    AtlasMaker();
    ~AtlasMaker();
};