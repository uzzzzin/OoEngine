#include "pch.h"
#include "CMesh.h"

#include "CDevice.h"

CMesh::CMesh(bool _bEngine)
    : CAsset(ASSET_TYPE::MESH, _bEngine)
    , m_VtxCount(0)
    , m_VBDesc()
    , m_VtxSysMem(nullptr)
    , m_IdxCount(0)
    , m_IBDesc()
    , m_IdxSysMem(nullptr)
{
}

CMesh::~CMesh()
{
    if (nullptr != m_VtxSysMem)
        delete m_VtxSysMem;

    if (nullptr != m_IdxSysMem)
        delete m_IdxSysMem;
}

int CMesh::Create(Vtx* _VtxSysMem, UINT _VtxCount, UINT* _IdxSysMem, UINT _IdxCount)
{
    m_VtxCount = _VtxCount;
    m_IdxCount = _IdxCount;

    // Vertex Buffer Desc
    m_VBDesc = {};
    m_VBDesc.ByteWidth = sizeof(Vtx) * _VtxCount;
    m_VBDesc.StructureByteStride = sizeof(Vtx);
    m_VBDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    m_VBDesc.CPUAccessFlags = 0; // CPU에서 읽고 쓰기 안 됨.
    m_VBDesc.Usage = D3D11_USAGE_DEFAULT;

    D3D11_SUBRESOURCE_DATA tSubData = {};
    tSubData.pSysMem = _VtxSysMem;

    // Vertex Buffer Create
    if (FAILED(DEVICE->CreateBuffer(&m_VBDesc, &tSubData, m_VB.GetAddressOf())))
    {
        MessageBox(nullptr, L"버텍스 버퍼 생성을 실패했다.", L"오류", MB_OK);
        return E_FAIL;
    }

    // Index Buffer Desc
    m_IBDesc = {};
    m_IBDesc.ByteWidth = sizeof(UINT) * _IdxCount;
    m_IBDesc.StructureByteStride = sizeof(UINT);
    m_IBDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

    m_IBDesc.CPUAccessFlags = 0;
    m_IBDesc.Usage = D3D11_USAGE_DEFAULT;

    tSubData = {};
    tSubData.pSysMem = _IdxSysMem;

    // Index Buffer Create
    if (FAILED(DEVICE->CreateBuffer(&m_IBDesc, &tSubData, m_IB.GetAddressOf())))
    {
        MessageBox(nullptr, L"인덱스 버퍼 생성을 실패했다.", L"오류", MB_OK);
        return E_FAIL;
    }

    // SysMem(원본 정점정보, 인덱스 정보) 를 계속 안정적으로 들고 있기 위해 저장.
    m_VtxSysMem = new Vtx[m_VtxCount];
    memcpy(m_VtxSysMem, _VtxSysMem, sizeof(Vtx) * m_VtxCount);

    m_IdxSysMem = new UINT[m_IdxCount];
    memcpy(m_IdxSysMem, _IdxSysMem, sizeof(UINT) * m_IdxCount);

    SET_D3D_DEBUG_NAME(m_VB, GetName()+L"_VB");
    SET_D3D_DEBUG_NAME(m_IB, GetName()+L"_IB");
    return 0;
}

void CMesh::UpdateData()
{
    UINT Stride = sizeof(Vtx);
    UINT Offset = 0;

    CONTEXT->IASetVertexBuffers(0, 1, m_VB.GetAddressOf(), &Stride, &Offset);
    CONTEXT->IASetIndexBuffer(m_IB.Get(), DXGI_FORMAT_R32_UINT, 0);
}



void CMesh::render()
{
    UpdateData();
    CONTEXT->DrawIndexed(m_IdxCount, 0, 0);
}

void CMesh::render_particle(UINT _instanceCount)
{
    UpdateData();
    CONTEXT->DrawIndexedInstanced(m_IdxCount, _instanceCount, 0, 0, 0);
}
