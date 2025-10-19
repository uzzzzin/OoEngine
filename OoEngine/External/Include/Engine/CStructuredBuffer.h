#pragma once
#include "CEntity.h"

enum class SB_TYPE
{
    READ_ONLY, // SRV_ONLY
    READ_WRITE, // SRV_UAV
};

class CStructuredBuffer :
    public CEntity
{
private:
    ComPtr<ID3D11Buffer>                m_SB;       // 메인, 데이터 바인딩 용도로 쓰이는 버퍼
    ComPtr<ID3D11Buffer>                m_SB_Read;  // SysMem -> GPU, CPU가 GPU가 처리한 것을 읽기 위해 사용하는 버퍼. == GPU의 것을 CPU가 읽겠어요.
    ComPtr<ID3D11Buffer>                m_SB_Write; // GPU -> SysMem, CPU가 데이터를 GPU로 전송할 때 사용하는 버퍼. == GPU에 CPU의 것을 쓰겠어요(write).

    SB_TYPE                             m_Type;
    bool                                m_bAllowCPUAccess; // 구조화 버퍼에 저장된 내용이 CPU에서 읽어들일 수 있는지, 
    // true : CPU <-> GPU 가능. false : CPU가 GPU에 데이터를 보내고 GPU가 읽는 읽기 전용 버퍼

    ComPtr<ID3D11ShaderResourceView>    m_SRV; // 텍스처와 같은 종류의 레지스터 공간(t)을 사용 -> 접근 또한 텍스처와 동일한 SRV를 통해서 함
    ComPtr<ID3D11UnorderedAccessView>   m_UAV;

    UINT                                m_ElementSize;  // 프레임 마다 GPU가 읽는 구조체 하나의 사이즈
    UINT                                m_ElementCount; // 위 사이즈(ElementSize)의 구조체의 개수

    UINT                                m_SRV_RegisterNum; // 제일 최근에 바인딩한 레지스터 넘버
    UINT                                m_UAV_RegisterNum;

public:
    int Create(UINT _ElementSize, UINT _ElementCount, SB_TYPE _Type, bool _bAllowCPUAccess = false, void* _pSysMem = nullptr);
    void SetAllowCPUAccess(bool _b) { m_bAllowCPUAccess = _b; }


    void UpdateData(UINT _RegisterNum);
    void UpdateData_CS_SRV(UINT _RegisterNum);
    void UpdateData_CS_UAV(UINT _RegisterNum);
    void Clear_SRV();
    void Clear_UAV();
    void SetData(void* _SysMem, UINT _ElementCount = 0);
    void GetData(void* _Dest, UINT _ElementCount = 0);

    UINT GetElementSize() { return m_ElementSize; }
    UINT GetElementCount() { return m_ElementCount; }

public:
    CLONE(CStructuredBuffer)
    CStructuredBuffer();
    CStructuredBuffer(const CStructuredBuffer& _Other);
    ~CStructuredBuffer();
};


// [0] ─┬───────────┐
// [1] ─┼───────────┤
// [2] ─┼───────────┤ ← GPU는 Buffer의 총 길이를 모르기 때문에
// [3] ─┼───────────┘    "구조체 개수" (Element Count)를 따로 알려줘야
// ...                 어디까지 읽을 수 있는지 판단 가능 (Size 단위로 데이터를 읽음)
// [1023]
