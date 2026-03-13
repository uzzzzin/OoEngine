#pragma once
#include <Engine/CScript.h>

class CHaikuSwordScript :
    public CScript
{
private:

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

