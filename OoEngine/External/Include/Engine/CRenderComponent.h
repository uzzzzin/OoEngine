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
    Ptr<CMaterial> GetDynamicMaterial();
    Ptr<CMaterial> GetSharedMaterial() { return m_SharedMtrl; }
    void RevertToSharedMaterial(); // Cur Mtrl : Dynamic -> Shared Mtrl

public:
    virtual void finaltick() {};
    virtual void UpdateData() = 0;
    virtual void render() = 0;

public:
    CRenderComponent(COMPONENT_TYPE _Type);
    ~CRenderComponent();
};

