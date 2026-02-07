#pragma once
#include <Engine/CScript.h>
class CHaikuScript :
    public CScript
{
private:
    int     m_curWalkDir; // 1 = ¿À¸¥ÂÊ, 2 = ¿ÞÂÊ

    vector<CGameObject*>    m_vecGrounds; // ¹â°í ÀÖ´Â ÇÃ·§Æû °ü¸® º¤ÅÍ
    int                     m_OverlapGroundCount; // ¹â°í ÀÖ´Â ÇÃ·§Æû °³¼ö

public:
    int GetCurWalkDir() { return m_curWalkDir; }

    void AddOverlapGround(CGameObject* _pObejct); // Ãæµ¹ÁßÀÎ ÇÃ·§Æû °³¼ö Ãß°¡
    void SubOverlapGround(CGameObject* _pObejct); // Ãæµ¹ÁßÀÎ ÇÃ·§Æû °³¼ö °¨¼Ò
    int GetOverlapGroundCount() { return m_OverlapGroundCount; }

private:
    virtual void tick() override;
    virtual void begin() override;

    virtual void BeginOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider);
    virtual void Overlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider);
    virtual void EndOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider);

    virtual void SaveToFile(FILE* _File);
    virtual void LoadFromFile(FILE* _File);
public:
    CLONE(CHaikuScript)
    CHaikuScript();
    ~CHaikuScript();
};

