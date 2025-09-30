#include "pch.h"
#include "CConstBuffer.h"

#include "CDevice.h"

CConstBuffer::CConstBuffer(CB_TYPE _Type)
    : m_Desc{}
	, m_Type(_Type)
	, m_BufferSize()
{
}

CConstBuffer::~CConstBuffer()
{
}

int CConstBuffer::Create(UINT _bufferSize)
{
	m_BufferSize = _bufferSize;

	// 상수 버퍼 구조체 크기가 16바이트의 배수인지 체크하기
	if (m_BufferSize % 16 != 0)
	{
		MessageBox(nullptr, L"상수 버퍼 크기는 반드시 16 Byte의 배수여야 합니다!", L"Init 오류", MB_OK);
		return E_FAIL;
	}

	m_Desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	m_Desc.ByteWidth = m_BufferSize;
	m_Desc.MiscFlags = 0;

	m_Desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE; // CPU도 버퍼 접근, 수정 가능
	m_Desc.Usage = D3D11_USAGE_DYNAMIC;

	// 상수 버퍼 생성
	if (FAILED(DEVICE->CreateBuffer(&m_Desc, nullptr, m_CB.GetAddressOf())))
	{
		MessageBox(nullptr, L"상수 버퍼 생성 실패", L"Init 오류", MB_OK);
		return E_FAIL;
	}

	return S_OK;
}

void CConstBuffer::SetData(void* _Src)
{
	// CPU -> GPU
	D3D11_MAPPED_SUBRESOURCE tSub = {};
	CONTEXT->Map(m_CB.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &tSub);
	memcpy(tSub.pData, _Src, m_Desc.ByteWidth);
	CONTEXT->Unmap(m_CB.Get(), 0);
}

void CConstBuffer::UpdateData()
{
	CONTEXT->VSSetConstantBuffers((UINT)m_Type, 1, m_CB.GetAddressOf());
	CONTEXT->HSSetConstantBuffers((UINT)m_Type, 1, m_CB.GetAddressOf());
	CONTEXT->DSSetConstantBuffers((UINT)m_Type, 1, m_CB.GetAddressOf());
	CONTEXT->GSSetConstantBuffers((UINT)m_Type, 1, m_CB.GetAddressOf());
	CONTEXT->PSSetConstantBuffers((UINT)m_Type, 1, m_CB.GetAddressOf());
}

void CConstBuffer::UpdateData_CS()
{
	CONTEXT->CSSetConstantBuffers((UINT)m_Type, 1, m_CB.GetAddressOf());
}

void CConstBuffer::Clear()
{
	ID3D11Buffer* pBuffer = nullptr;
	CONTEXT->VSSetConstantBuffers((UINT)m_Type, 1, &pBuffer);
	CONTEXT->DSSetConstantBuffers((UINT)m_Type, 1, &pBuffer);
	CONTEXT->HSSetConstantBuffers((UINT)m_Type, 1, &pBuffer);
	CONTEXT->GSSetConstantBuffers((UINT)m_Type, 1, &pBuffer);
	CONTEXT->PSSetConstantBuffers((UINT)m_Type, 1, &pBuffer);
}
