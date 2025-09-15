#pragma once
#include "CEntity.h"
#include "CGameObject.h"
class CRenderComponent;

#define GET_OTHER_COMPONENT(Type) C##Type* Type() { return m_Owner->Type(); }

class CComponent :
    public CEntity
{
private:
    const COMPONENT_TYPE    m_Type;
    CGameObject*            m_Owner;

public:
    COMPONENT_TYPE GetType() { return m_Type; }
    CGameObject* GetOwner() { return m_Owner; }
    CRenderComponent* GetRenderComponent() { return m_Owner->GetRenderComponent(); }

    GET_OTHER_COMPONENT(Transform);
    GET_OTHER_COMPONENT(MeshRender);
    GET_OTHER_COMPONENT(Camera);
    GET_OTHER_COMPONENT(Collider2D);
    GET_OTHER_COMPONENT(Animator2D);
    GET_OTHER_COMPONENT(Light2D);
    GET_OTHER_COMPONENT(TileMap);
    GET_OTHER_COMPONENT(ParticleSystem);
    GET_OTHER_COMPONENT(StateMachine);
    GET_OTHER_COMPONENT(Movement);

    virtual void SaveToFile(FILE* _File) = 0;
    virtual void LoadFromFile(FILE* _File) = 0;

public:
    virtual void begin() {}
    virtual void tick() {}
    virtual void finaltick() = 0;
    virtual void UpdateData() {};

public:
    // 진짜 각자 컴포넌트들이 Clone을 구현할 수 있도록 구현을 지연시킴.
    virtual CComponent* Clone() = 0;

    CComponent(COMPONENT_TYPE _Type);
    CComponent(const CComponent& _Other);
    ~CComponent();

    friend class CGameObject;
};

