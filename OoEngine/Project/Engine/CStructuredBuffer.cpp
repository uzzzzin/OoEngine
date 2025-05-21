#include "pch.h"
#include "CStructuredBuffer.h"

#include "CDevice.h"

CStructuredBuffer::CStructuredBuffer()
	: m_ElementSize(0)
	, m_ElementCount(0)
	, m_Type(SB_TYPE::READ_ONLY)
	, m_bAllowCPUAccess(false)
{
}

CStructuredBuffer::~CStructuredBuffer()
{
}

int CStructuredBuffer::Create(UINT _ElementSize, UINT _ElementCount, SB_TYPE _Type, bool _bAllowCPUAccess, void* _pSysMem)
{
	assert(!(_ElementSize % 16)); // 버퍼 크기가 16의 배수인지 체크

	// 기존에 가리키던 버퍼나 SRV를 가리키지 않는다.
	// (알아서 레퍼런스 카운트를 줄이고 메모리 해제 될 수 있도록)
	m_SB = nullptr;
	m_SRV = nullptr;
	m_SB_Read = nullptr;
	m_SB_Write = nullptr;

	m_Type = _Type;
	m_bAllowCPUAccess = _bAllowCPUAccess;

	m_ElementSize = _ElementSize;
	m_ElementCount = _ElementCount;

	D3D11_BUFFER_DESC tDesc = {};
	tDesc.ByteWidth = m_ElementSize * m_ElementCount;
	tDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE; // 텍스처 레지스터에 전달해야 하니까 SR
	tDesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED; // 구조화 버퍼로 사용할 거예요.
	tDesc.StructureByteStride = m_ElementSize; // 어떤 간격으로 데이터를 읽어들일지 == 구조체 사이즈 하나 단위로

	tDesc.CPUAccessFlags = 0; // CPU 접근 X 상태예요.
	tDesc.Usage = D3D11_USAGE_DEFAULT;

	HRESULT hr = E_FAIL;
	if (nullptr == _pSysMem)
	{
		hr = DEVICE->CreateBuffer(&tDesc, nullptr, m_SB.GetAddressOf());
	}
	else
	{	// 기본 데이터가 있어요.
		D3D11_SUBRESOURCE_DATA tSub = {};
		tSub.pSysMem = _pSysMem; // 데이터 담아서 초기화해요.
		hr = DEVICE->CreateBuffer(&tDesc, &tSub, m_SB.GetAddressOf());
	}

	if (FAILED(hr)) 
		return E_FAIL;

	SET_D3D_DEBUG_NAME(m_SB, GetName());

	// Shader Resource View 생성
	D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc = {};
	SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFER; // 버퍼에서 사용하는 SRV 예요.
	SRVDesc.Buffer.NumElements = m_ElementCount;

	hr = DEVICE->CreateShaderResourceView(m_SB.Get(), &SRVDesc, m_SRV.GetAddressOf());

	if (FAILED(hr)) 
		return E_FAIL;

	SET_D3D_DEBUG_NAME(m_SRV, GetName() + L"_SRV");

	if (true == m_bAllowCPUAccess) // CPU에서 SB의 데이터를 이용할 생각이에요.
	{
		// (CPU가 데이터를 동적으로 수정해야 하거나?) GPU에서 처리한 결과를 CPU가 읽어야 할 필요성이 있기 때문에, 
		// 읽기용 및 쓰기용 버퍼를 모두 생성하여 데이터의 전송과 처리를 효율적으로 관리합니닷.
		
		// 쓰기 전용 버퍼로 쓰고 메인 버퍼로 데이터를 옮김.
		// 메인 버퍼에 든 데이터를 읽기 전용 버퍼로 옮기고 데이터를 읽어옴.
		
		// Write Buffer
		// CPU의 데이터를 GPU에 쓴다
		// 아래 두 옵션은 런타임 중에 GPU로 메모리 복사가 가능한 옵션.
		tDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		tDesc.Usage = D3D11_USAGE_DYNAMIC; // CPU 에서 쓰기가 가능.
		hr = DEVICE->CreateBuffer(&tDesc, nullptr, m_SB_Write.GetAddressOf());
		SET_D3D_DEBUG_NAME(m_SB_Write, GetName() + L"_Write");

		// Read Buffer
		// GPU의 데이터를 CPU가 읽는다
		tDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
		tDesc.Usage = D3D11_USAGE_DEFAULT;
		hr = DEVICE->CreateBuffer(&tDesc, nullptr, m_SB_Read.GetAddressOf());
		SET_D3D_DEBUG_NAME(m_SB_Read, GetName() + L"_Read");
	}

	return 0;
}

void CStructuredBuffer::UpdateData(UINT _RegisterNum)
{
	CONTEXT->VSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
	CONTEXT->HSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
	CONTEXT->DSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
	CONTEXT->GSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
	CONTEXT->PSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
}

void CStructuredBuffer::SetData(void* _SysMem, UINT _ElementCount)
{
	assert(m_bAllowCPUAccess);

	if (0 == _ElementCount) // Count를 지정하지 않았다는 것
		_ElementCount = m_ElementCount; // == 원래 갖고 있던 SB의 최대 Count만큼 데이터를 Set하겠다..

	// 입력 데이터가 SB보다 더 큰 경우
	if (m_ElementCount < _ElementCount)
	{
		Create(m_ElementSize, _ElementCount, m_Type, m_bAllowCPUAccess, nullptr);
	}

	// 쓰기 전용 버퍼로 쓰고 메인 버퍼로 데이터를 옮김.
	// 그리고 ElementCount 에 해당하는 양만큼만 보내겠다는..
	D3D11_MAPPED_SUBRESOURCE tSub = {};
	CONTEXT->Map(m_SB_Write.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &tSub);
	memcpy(tSub.pData, _SysMem, m_ElementSize * _ElementCount);
	CONTEXT->Unmap(m_SB_Write.Get(), 0);

	// Write Buffer -> Main Buffer
	CONTEXT->CopyResource(m_SB.Get(), m_SB_Write.Get());
}

void CStructuredBuffer::GetData(void* _Dest, UINT _ElementCount)
{
	assert(m_bAllowCPUAccess);

	if (0 == _ElementCount)
		_ElementCount = m_ElementCount;

	// 메인 버퍼에 든 데이터를 읽기 전용 버퍼로 옮기고 데이터를 읽어옴.
	
	// Main Buffer -> Read Buffer
	CONTEXT->CopyResource(m_SB_Read.Get(), m_SB.Get());

	D3D11_MAPPED_SUBRESOURCE tSub = {};
	CONTEXT->Map(m_SB_Read.Get(), 0, D3D11_MAP_READ, 0, &tSub);
	memcpy(_Dest, tSub.pData, m_ElementSize * _ElementCount);
	CONTEXT->Unmap(m_SB_Read.Get(), 0);
}
