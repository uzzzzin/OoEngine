#pragma once
#include "EditorUI.h"
class MaterialEditor :
    public EditorUI
{
private:

    int             startOffset;
    int             descOffset;
    int             nextItemWidth;

    Ptr<CMaterial>  m_TargetMtrl;

    // 현재 클릭된 Texture Parameter
    TEX_PARAM   curClickedTexParam;

    // SCALAR_PARAM
    int                         m_IntArr[4];
    float                       m_FloatArr[4];
    Vec2                        m_Vec2Arr[4];
    Vec4                       m_Vec4Arr[4];
    Matrix                      m_MatArr[4];

    // SCALAR_PARAM_DESC
    string                      m_IntDescArr[4];
    string                      m_FloatDescArr[4];
    string                      m_Vec2DescArr[4];
    string                      m_Vec4DescArr[4];
    string                      m_MatDescArr[4];

public:
    // TexParam의 Texture를 교체할 때 반응하는 델리게이트 함수
    UINT OnTexParamTexSelected(DWORD_PTR _Selected);

public:
    void SaveMtrl(); // Mtrl 저장
    void LoadMtrl(); // Mtrl 로드 및 타겟 Mtrl 세팅
    void LoadParam(); // 타겟 Mtrl의 Parameter를 에디터 멤버 변수에 세팅하는 함수
    void ClearEditor();

public:
    virtual void render_tick(); // 자식 ImGui에서 채울 tick 부분

public:
    MaterialEditor();
    ~MaterialEditor();
};

