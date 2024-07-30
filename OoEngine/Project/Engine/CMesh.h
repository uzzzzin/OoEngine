#pragma once
#include "CAsset.h"
class CMesh :
    public CAsset
{
private:
    // Vertex Buffer
    ComPtr<ID3D11Buffer>	m_VB;
    D3D11_BUFFER_DESC       m_VBDesc;
    UINT                    m_VtxCount;
    void* m_VtxSysMem;
   
    // Index Buffer
    ComPtr<ID3D11Buffer>	m_IB;
    D3D11_BUFFER_DESC       m_IBDesc;
    UINT                    m_IdxCount;
    void* m_IdxSysMem;

public:
    int Create(void* _Vtx, UINT _VtxCount, void* _Idx, UINT _IdxCount);
    void render();

private:
    void UpdateData();

public:
    CMesh();
    ~CMesh();
};

