#pragma once
#include "CEntity.h"
class CConstBuffer :
    public CEntity
{
private:
    D3D11_BUFFER_DESC       m_Desc;
    ComPtr<ID3D11Buffer>    m_CB;

    UINT                    m_BufferSize; // 상수 버퍼는 사이즈가 16배수여야 해요.
    CB_TYPE                 m_Type; // == (UINT)Register Number

public:
    int Create(UINT _bufferSize);

    void SetData(void* _Src); // CPU -> GPU

    void UpdateData();
    void UpdateData_CS();
    void Clear();

    ID3D11Buffer* GetCB() { return m_CB.Get(); }

    CLONE_DISABLE(CConstBuffer)
public:
    CConstBuffer(CB_TYPE _Type); // 상수 버퍼의 용도는 생성할 때 지정해줌.
    ~CConstBuffer();
};

