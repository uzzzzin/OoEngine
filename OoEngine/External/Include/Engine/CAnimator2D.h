#pragma once
#include "CComponent.h"
#include "CTexture.h"

class CAnim;

class CAnimator2D :
    public CComponent
{
private:
    map<wstring, CAnim*>    m_mapAnim; // GO의 애니메이션들을 담음
    CAnim*                  m_CurAnim; // GO가 실행하고 있는 현재 애니메이션
    bool                    m_bRepeat;

public:
    static void Clear();

    void Play(const wstring& _strAnimName, bool _repeat = true);

    // _LeftTop, _SliceSize, _Offset : 픽셀 단위
    void Create(const wstring& _strKey, Ptr<CTexture> _AtlasTex, Vec2 _vSliceSize, Vec2 _LeftTop, Vec2 _OffsetSize, int _FrmCount, float _FPS);

    CAnim* FindAnim(const wstring& _strAnimName);

public:
    virtual void finaltick() override;
    void UpdateData();

    virtual void SaveToFile(FILE* _File) override;
    virtual void LoadFromFile(FILE* _File) override;

public:
    CLONE(CAnimator2D)
    CAnimator2D();
    CAnimator2D(const CAnimator2D& _Other);
    ~CAnimator2D();
};