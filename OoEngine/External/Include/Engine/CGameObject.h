#pragma once
#include "CEntity.h"

#define GET_COMPONENT(Type, TYPE) class C##Type* Type() { return (C##Type*)m_arrComs[(UINT)COMPONENT_TYPE::##TYPE]; }

class CComponent;
class CRenderComponent;
class CScript;

class CGameObject :
    public CEntity
{
private:
    CComponent* m_arrComs[(UINT)COMPONENT_TYPE::END];
    CRenderComponent* m_RenderCom;
    vector<CScript*>        m_vecScripts;

    // GO 계층구조
    // 부모가 자식을 가짐. 입양, 파양
    CGameObject* m_Parent;
    vector<CGameObject*>    m_vecChild;

    int                     m_iLayerNum;    // GO가 소속되어있는 Layer의 Index, 무소속 : -1

    bool                    m_bDead;

public:
    void AddComponent(CComponent* _Component); // Add Script 포함
    void RemoveComponent(COMPONENT_TYPE _type);
    void RemoveScript(int _scriptType);

    CComponent* GetComponent(COMPONENT_TYPE _Type) { return m_arrComs[(UINT)_Type]; }
    CRenderComponent* GetRenderComponent() { return m_RenderCom; }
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
    GET_COMPONENT(Light2D, LIGHT2D);
    GET_COMPONENT(TileMap, TILEMAP);
    GET_COMPONENT(ParticleSystem, PARTICLESYSTEM);
    GET_COMPONENT(StateMachine, STATEMACHINE);
    GET_COMPONENT(Movement, MOVEMENT)

    const vector<CGameObject*>& GetChildren() { return m_vecChild; }
    CGameObject* GetParent() { return m_Parent; }
    int GetLayerIdx() { return m_iLayerNum; }
    void SetLayerIdx(int _LayerIdx) { m_iLayerNum = _LayerIdx; }

    void AddChild(CGameObject* _Child);
    void AddChild(CGameObject* _Child, int _ChildIdx);
    void AddChild_Load(CGameObject* _Child);
    int DisconnectWithParent(); // 내 윗층에 있는 GO와 관계를 끊겠어요
    int DisconnectWithLayer(); // 내가 소속된 Layer를 탈퇴하겠어요
    bool IsAncestor(CGameObject* _GO); // 인자로 들어온 GO가 제 조상님인가요?

    void ChangeLayer(int _LayerIdx);

    void Destroy();
    bool IsDead() { return m_bDead; }

public:
    void begin();       // 레벨이 시작될 때, 레벨에 합류할 때
    void tick();        // 매 프레임 마다 호출

    virtual void finaltick();   // tick()이 끝나고 tick()에서 일어난 일들에 대한 마무리 작업을 수행, 
                        // 렌더링 전에 리소스를 바인딩하거나 관련 데이터 연산을 진행

    void render();      // 화면에 그려짐

public:
    CLONE(CGameObject)
    CGameObject();
    CGameObject(const CGameObject& _Other);
    ~CGameObject();

    friend class CLayer;
    friend class CTaskMgr; // Dead 세팅해야지
};

