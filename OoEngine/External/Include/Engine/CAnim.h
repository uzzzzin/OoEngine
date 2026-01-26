#pragma once
#include "CEntity.h"
#include "CTexture.h"
struct tAnimFrm
{
    Vec2    vSliceSize;
    Vec2    vLeftTop;
    Vec2    vOffset;
    float   Duration;
};

class CAnimator2D;

class CAnim :
    public CEntity
{
private:
    CAnimator2D*        m_Animator;

    vector<tAnimFrm>    m_vecFrm; // Frame 모여있는
    int                 m_CurFrmIdx; // 현재 GO가 실행중인 애니메이션의 인덱스
    bool                m_bFinish;

    Ptr<CTexture>       m_AtlasTex;

    float               m_AccTime; // 애니메이션 Play 누적 시간

public:
    const vector<tAnimFrm>& GetVecFrm() { return m_vecFrm; }
    Ptr<CTexture> GetAtlasTex() { return m_AtlasTex; }

public:
    bool IsFinish() { return m_bFinish; }
    void Reset() // 애니메이션이 Finish 되고 다시 시작할 때 Default 값 세팅.
    {
        m_CurFrmIdx = 0;
        m_AccTime = 0;
        m_bFinish = false;
    }
    void setAnimator(CAnimator2D* _Owner) { m_Animator = _Owner; }

    void SetAnimData(vector<tAnimFrm> _vecFrm, Ptr<CTexture> _Atlas);

public:
    void finaltick();
    void UpdateData();
    static void Clear();

    virtual void SaveToFile(FILE* _File);
    virtual void LoadFromFile(FILE* _File);

    void Create(CAnimator2D* _Animator, Ptr<CTexture> _Atlas,
        Vec2 _vSliceSize, Vec2 _vLeftTop, Vec2 _vOffset, int _FrmCount, float _FPS);

   void Create(CAnimator2D* _Animator, Ptr<CTexture> _Atlas, const vector<tAnimFrm>& _vecFrm);

public:
    CLONE(CAnim)
    CAnim();
    CAnim(const CAnim& _Other);
    ~CAnim();

    friend class CAnimator2D;
};

