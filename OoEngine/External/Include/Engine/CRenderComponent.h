#pragma once
#include "CComponent.h"

#include "CMesh.h"
#include "CMaterial.h"

class CRenderComponent :
    public CComponent
{
private:
    Ptr<CMesh>      m_Mesh;
    //Ptr<CMaterial>  m_Material;

    Ptr<CMaterial>  m_CurMtrl;      // 현재 사용중인 Mtrl
    Ptr<CMaterial>  m_SharedMtrl;   // 공유된 Mtrl, AssetMgr가 알고 있는 Mtrl임
    Ptr<CMaterial>  m_DynamicMtrl;  // 원본 Mtrl의 사본Mtrl

public:
    void SetMesh(Ptr<CMesh> _Mesh) { m_Mesh = _Mesh; }
    void SetMaterial(Ptr<CMaterial> _Mtrl); // 세팅할 Mtrl은 Dynamic Mtrl이 아니라 AssetMgr가 알고 있는 Mtrl이어야 해요.

    Ptr<CMesh> GetMesh() { return m_Mesh; }
    Ptr<CMaterial> GetMaterial() { return m_CurMtrl; }
    //TODO 동적 재질은 레벨이 플레이 모드일 때만 사용가능하도록 함.
    //TODO 레벨이 플레이 되는 도중에 필요한 순간에 일시적으로 복제를 떠서 쓰는 것.
    //TODO 레벨이 플레이 상태가 아닐 때는, 동적 재질은 존재하지 않는 것.? 사용하지 않는 것.
    //TODO 그래서 AssetMgr에도 동적 재질을 등록하지 않는 거임.. 이 RenderComponent의 비밀스런 소유물 정도
    //TODO 플레이 상태가 아닐 때 SharedMtrl을 이용해 참조할 Mtrl이 이거다~ 라고 알려주는정도...의 용도?
    Ptr<CMaterial> GetDynamicMaterial();
    Ptr<CMaterial> GetSharedMaterial() { return m_SharedMtrl; }
    void RevertToSharedMaterial(); // Cur Mtrl : Dynamic -> Shared Mtrl

public:
    virtual void finaltick() {};
    virtual void UpdateData() = 0;
    virtual void render() = 0;

    virtual void SaveToFile(FILE* _File) override;
    virtual void LoadFromFile(FILE* _File) override;

public:
    CRenderComponent(COMPONENT_TYPE _Type);
    CRenderComponent(const CRenderComponent& _Other);
    ~CRenderComponent();
};

