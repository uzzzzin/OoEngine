#pragma once
#include "CEntity.h"

enum class SB_TYPE
{
    READ_ONLY,
    READ_WRITE,
};

class CStructuredBuffer :
    public CEntity
{
private:
    ComPtr<ID3D11Buffer>                m_SB; // GPU가 쓰고 읽는 공간. CPU는 여기에 직접 접근하지 않아요.
    ComPtr<ID3D11ShaderResourceView>    m_SRV; // 쉐이더에서 이 버퍼를 접근할 수 있도록.

    bool                                m_bAllowCPUAccess; // true : CPU <-> GPU 가능. false : GPU 단독 사용.
    SB_TYPE                             m_Type;

    ComPtr<ID3D11Buffer>                m_SB_Read;  // CPU가 GPU가 처리한 것을 읽기 위해 사용하는 버퍼. == GPU의 것을 CPU가 읽겠어요.
    ComPtr<ID3D11Buffer>                m_SB_Write; // CPU가 데이터를 GPU로 전송할 때 사용하는 버퍼. == GPU에 CPU의 것을 쓰겠어요(write).

    UINT                                m_ElementCount; // 구조체 요소의 개수.
    UINT                                m_ElementSize;  // 요소의 사이즈

public:
    int Create(UINT _ElementSize, UINT _ElementCount, SB_TYPE _Type, bool _bAllowCPUAccess = false, void* _pSysMem = nullptr);
    
    void UpdateData(UINT _RegisterNum);
    void SetData(void* _SysMem, UINT _ElementCount = 0);
    void GetData(void* _Dest, UINT _ElementCount = 0);

    UINT GetElementSize() { return m_ElementSize; }
    UINT GetElementCount() { return m_ElementCount; }

public:
    CStructuredBuffer();
    ~CStructuredBuffer();
};

