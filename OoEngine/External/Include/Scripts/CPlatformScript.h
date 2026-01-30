#pragma once
#include <Engine/CScript.h>

class CPlatformScript : public CScript
{
private:
    int     m_bSideCollision; // not 0 : 사방이 막힌 벽돌 / 0: 위만 밟히는 발판(구름)
    float   m_fPermitRange;   // 모서리 판정 관용 범위 (보정 범위) (살짝 걸쳐도 올라가게)

public:
    virtual void begin() override;
    virtual void tick() override;

private:
    // 플레이어의 위치를 강제로 수정하고, 속도를 0으로 만드는 함수들
    // 인자 - 충돌한 GO, 플랫폼(this)의 부딪힌 부분의 좌표(해당 방향의 좌표만), 충돌한 GO의 높이,너비
    void SnapToTop(CGameObject* _ColGO, float _PlatformTop, float _GOHeight); // 밟았을 때 -> 플랫폼의 윗면에 붙이기
    void SnapToBottom(CGameObject* _ColGO, float _PlatformBottom, float _GOHeight); // 머리 박았을 때 -> 플랫폼의 아래로 보내기
    void SnapToLeft(CGameObject* _ColGO, float _PlatformLeft, float _GOWidth);    // 왼쪽 벽 -> 플랫폼의 왼쪽 벽에 붙이기
    void SnapToRight(CGameObject* _ColGO, float _PlatformRight, float _GOWidth);  // 오른쪽 벽 -> 플랫폼의 오른쪽 벽에 붙이기

public:
    // 충돌 이벤트
    virtual void BeginOverlap(CCollider2D* _MyCol, CGameObject* _OtherGO, CCollider2D* _OtherCol) override; // 어떤 방향으로 충돌했는지 판단하고 처리를 시작해줘야 함.
    virtual void Overlap(CCollider2D* _MyCol, CGameObject* _OtherGO, CCollider2D* _OtherCol) override; // 위치 보정 유지
    virtual void EndOverlap(CCollider2D* _MyCol, CGameObject* _OtherGO, CCollider2D* _OtherCol) override;

    // 파일 저장/로드
    virtual void SaveToFile(FILE* _File) override;
    virtual void LoadFromFile(FILE* _File) override;

    CLONE(CPlatformScript);
public:
    CPlatformScript();
    ~CPlatformScript();
};