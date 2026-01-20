#pragma once
#include "CComponent.h"
#include "CTexture.h"

class CAnim;
struct tAnimFrm; // 구조체 전방선언

class CAnimator2D :
    public CComponent
{
private:
    map<wstring, CAnim*>    m_mapAnim; // GO의 애니메이션들을 담음
    CAnim*                  m_CurAnim; // GO가 실행하고 있는 현재 애니메이션
    bool                    m_bRepeat;

public:
    CAnim* GetCurAnim() { return m_CurAnim; }
    bool GetAnimRepeat() { return m_bRepeat; }
    const map<wstring, CAnim*>& GetMapAnim() { return m_mapAnim; }

public:
    CAnim* FindAnim(const wstring& _strAnimName);
    const wstring& FindAnimKey(CAnim* _anim); // 애님을 통해 key를 알기 위함
    
    void Play(const wstring& _strAnimName, bool _repeat = true);

    static void Clear();

    // _LeftTop, _SliceSize, _Offset : 픽셀 단위
    void Create(const wstring& _strKey, Ptr<CTexture> _AtlasTex, Vec2 _vSliceSize, Vec2 _LeftTop, Vec2 _OffsetSize, int _FrmCount, float _FPS);
    void Create(const wstring& _strKey, Ptr<CTexture> _AtlasTex, const vector<tAnimFrm>& _vecFrm);

    void Delete(const wstring& _strKey); // Anim 삭제하기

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