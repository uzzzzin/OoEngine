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
    //void*                   m_VtxSysMem;
    Vtx*                   m_VtxSysMem;
   
    // Index Buffer
    ComPtr<ID3D11Buffer>	m_IB;
    D3D11_BUFFER_DESC       m_IBDesc;
    UINT                    m_IdxCount;
    //void*                   m_IdxSysMem;
    UINT*                   m_IdxSysMem;

public:
    UINT GetVtxCount() { return m_VtxCount; }
    UINT GetIdxCount() { return m_IdxCount; }

public:
    int Create(Vtx* _VtxSysMem, UINT _VtxCount, UINT* _IdxSysMem, UINT _IdxCount);
    void render();
    void render_particle(UINT _instanceCount);
private:
    virtual int Load(const wstring& _strFilePath) { return E_FAIL; }
    virtual int Save(const wstring& _strFilePath) { return E_FAIL; }

private:
    void UpdateData();

    CLONE_DISABLE(CMesh)
public:
    CMesh(bool _bEngine = false);
    ~CMesh();
};

