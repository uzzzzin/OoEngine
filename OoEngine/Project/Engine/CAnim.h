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
    void finaltick();
    void UpdateData();
    static void Clear();

    void Create(CAnimator2D* _Animator, Ptr<CTexture> _Atlas,
        Vec2 _vSliceSize, Vec2 _vLeftTop, Vec2 _vOffset, int _FrmCount, float _FPS);

public:
    CAnim();
    ~CAnim();
};

