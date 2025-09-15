#pragma once
#include "CComponent.h"

#include "CTimeMgr.h"
#include "CKeyMgr.h"

#include "CGameObject.h"
#include "components.h"

class CPrefab;

enum class PROPERTY_TYPE
{
    INT,
    FLOAT,
    VEC2,
    VEC3,
    VEC4,
    TEXTURE,
};

struct tScriptProperty
{
    PROPERTY_TYPE   Type;
    string          Desc;
    void*           pData; // 원본 변수의 주소
};

class CScript :
    public CComponent
{
private:
    const int                   m_iScriptType; // Enum값
    vector<tScriptProperty>     m_vecProperty;

public:
    UINT        GetScriptType() { return m_iScriptType; } // Enum

protected:
    void AddScriptProperty(PROPERTY_TYPE _Type, string _Desc, void* _pData) { m_vecProperty.push_back(tScriptProperty{_Type, _Desc, _pData}); }

public:
    const vector<tScriptProperty>& GetScriptProperty() { return m_vecProperty; }
    CGameObject* Instantiate(Ptr<CPrefab> _Prefab, int _LayerIdx, const Vec3& _WorldPos);

public:
    virtual void tick() = 0; // 로직을 담당할 tick은 Script에서 무조건 필요해요.
    virtual void finaltick() final {} // 자식 Script들은 finaltick을 안 쓸 거예요.
    //! component의 finaltick()을 통해 틱에서의 마지막 마무리 단계를 거친다.
    //! script 까지 finaltick()을 돌게 된다면?
    //! -> component들은 script에서 적용한 내용에 대한 처리를 하기 위해 finaltick()을 또 돌아야 하기 때문에
    //! 계속 계속 끝없는 처리를 해야 한다. 결국 시점이 꼬인다는 것..
    //! 그렇기 때문에 script의 finaltick()은 의도적으로 막는 것.

    virtual void BeginOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider) {} // 자식 Script들도 충돌 관련 함수는 쓸 수 있도록 할 거예요.
    virtual void Overlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider) {}
    virtual void EndOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider) {}

    //TODO 임시로 풀어놓은 것
    //TODO 나중에 다 막고 개별 Script에서 무조건 구현하는 식으로
    virtual void SaveToFile(FILE* _File) {}
    virtual void LoadFromFile(FILE* _File) {}
public:
    CScript(UINT _ScriptType);
    ~CScript();
};

