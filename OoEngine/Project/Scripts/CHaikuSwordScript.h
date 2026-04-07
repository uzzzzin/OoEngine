#pragma once
#include <Engine/CScript.h>

class CHaikuSwordScript :
    public CScript
{
private:

public:
    void PlayAttackAnim(wstring _haikuAnim, bool _bRepeat = true); // 인자는 하이쿠(Sword 아님)의 현재 Anim Key를 받아요
    void PlayIdleAnim(); // sword를 휘두르고 있지 않을 때 Idle Anim을 보여줌

private:
    virtual void begin() override;
    virtual void tick() override;

    virtual void BeginOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider) {};
    virtual void Overlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider) {};
    virtual void EndOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider) {} ;

    virtual void SaveToFile(FILE* _File) {};
    virtual void LoadFromFile(FILE* _File) {};
public:
    CLONE(CHaikuSwordScript)
    CHaikuSwordScript();
    ~CHaikuSwordScript();
};

