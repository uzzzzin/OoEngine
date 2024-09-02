#pragma once
#include "CEntity.h"

#define GET_COMPONENT(Type, TYPE) class C##Type* Type() { return (C##Type*)m_arrComs[(UINT)COMPONENT_TYPE::##TYPE]; }

class CComponent;
class CRenderComponent;
class CScript;
class CCamera;
class CCollider2D;

class CGameObject :
    public CEntity
{
private:
    CComponent*             m_arrComs[(UINT)COMPONENT_TYPE::END];
    CRenderComponent*       m_RenderCom;
    vector<CScript*>        m_vecScripts;

    // GO 계층구조
    // 부모가 자식을 가짐. 입양, 파양
    CGameObject*            m_Parent;
    vector<CGameObject*>    m_vecChild;
    
    int                     m_iLayerNum;    // GO가 소속되어있는 Layer의 Index, 무소속 : -1

    bool                    m_bDead;

public:
    void AddComponent(CComponent* _Component); // Add Script 포함

    CComponent* GetComponent(COMPONENT_TYPE _Type) { return m_arrComs[(UINT)_Type]; }
    const vector<CScript*>& GetScripts() { return m_vecScripts; }

    template<typename T>
    T* GetScript()
    {
        for (size_t i = 0; i < m_vecScripts.size(); ++i)
        {
            if (dynamic_cast<T*>(m_vecScripts[i]))
                return (T*)m_vecScripts[i];
        }
        return nullptr;
    }


    GET_COMPONENT(Transform, TRANSFORM);
    GET_COMPONENT(MeshRender, MESHRENDER);
    GET_COMPONENT(Camera, CAMERA);
    GET_COMPONENT(Collider2D, COLLIDER2D);
    GET_COMPONENT(Animator2D, ANIMATOR2D);

    CGameObject* GetParent() { return m_Parent; }
    void AddChild(CGameObject* _Child);
    void DisconnectWithParent(); // 내 윗층에 있는 GO와 관계를 끊겠어요
    void DisconnectWithLayer(); // 내가 소속된 Layer를 탈퇴하겠어요

    void Destory();
    bool IsDead() { return m_bDead; }

public:
    void begin();
    void tick();
    void finaltick();
    void render();

public:
    CGameObject();
    ~CGameObject();

    friend class CLayer;
    friend class CTaskMgr;
};

