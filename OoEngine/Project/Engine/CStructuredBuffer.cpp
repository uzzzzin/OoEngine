#include "pch.h"
#include "CStructuredBuffer.h"

#include "CDevice.h"

CStructuredBuffer::CStructuredBuffer()
	: m_ElementSize(0)
	, m_ElementCount(0)
	, m_Type(SB_TYPE::READ_ONLY)
	, m_bAllowCPUAccess(false)
	, m_SRV_RegisterNum(0)
	, m_UAV_RegisterNum(0)
{
}

CStructuredBuffer::CStructuredBuffer(const CStructuredBuffer& _Other)
	: CEntity(_Other)
	, m_SB(nullptr)
	, m_SB_Read(nullptr)
	, m_SB_Write(nullptr)
	, m_Type(_Other.m_Type)
	, m_bAllowCPUAccess(_Other.m_bAllowCPUAccess)
	, m_SRV(nullptr)
	, m_UAV(nullptr)
	, m_ElementSize(_Other.m_ElementSize)
	, m_ElementCount(_Other.m_ElementCount)
	, m_SRV_RegisterNum(0)
	, m_UAV_RegisterNum(0)
{
	Create(m_ElementSize, m_ElementCount, m_Type, m_bAllowCPUAccess);

	if (nullptr != _Other.m_SB)
	{
		CONTEXT->CopyResource(m_SB.Get(), _Other.m_SB.Get());
	}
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
	m_SB_Read = nullptr;
	m_SB_Write = nullptr;
	m_SRV = nullptr;
	m_UAV = nullptr;

	m_Type = _Type;
	m_bAllowCPUAccess = _bAllowCPUAccess;

	m_ElementSize = _ElementSize;
	m_ElementCount = _ElementCount;

	D3D11_BUFFER_DESC tDesc = {};
	tDesc.ByteWidth = m_ElementSize * m_ElementCount;
	tDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE; // 텍스처 레지스터에 전달해야 하니까 SRV
	
	if (SB_TYPE::READ_WRITE == m_Type)
	{
		tDesc.BindFlags |= D3D11_BIND_UNORDERED_ACCESS;
	}

	tDesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED; // 구조화 버퍼로 사용할 거예요.
	tDesc.StructureByteStride = m_ElementSize; // 어떤 간격으로 데이터를 읽어들일지 == 구조체 사이즈 하나 단위로

	// 메인 버퍼 -> CPU랑 소통 안 됨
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

	//if (FAILED(hr)) 
	//	return E_FAIL;

	if (FAILED(hr))
	{
		//MessageBox(nullptr, _strKey.c_str(), L" : Failed to Create Texture.", MB_OK);
		MessageBox(nullptr, L"구조화 버퍼 생성(리사이즈) 실패", L"Failed to Create Structured Buffer", MB_OK);
		return E_FAIL;
	}

	SET_D3D_DEBUG_NAME(m_SB, GetName());

	// Shader Resource View 생성
	D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc = {};
	SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFER; // 버퍼에서 사용하는 SRV 예요.
	SRVDesc.Buffer.NumElements = m_ElementCount;
	if (FAILED(DEVICE->CreateShaderResourceView(m_SB.Get(), &SRVDesc, m_SRV.GetAddressOf())))
	{
		assert(nullptr);
		return E_FAIL;
	}
	SET_D3D_DEBUG_NAME(m_SRV, GetName() + L"_SRV");

	// Unordered Access View 생성
	if (tDesc.BindFlags & D3D11_BIND_UNORDERED_ACCESS)
	{
		D3D11_UNORDERED_ACCESS_VIEW_DESC UAVDesc = {};
		UAVDesc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
		UAVDesc.Buffer.NumElements = m_ElementCount;
		if (FAILED(DEVICE->CreateUnorderedAccessView(m_SB.Get(), &UAVDesc, m_UAV.GetAddressOf())))
		{
			assert(nullptr);
			return E_FAIL;
		}

		SET_D3D_DEBUG_NAME(m_UAV, GetName() + L"_UAV");
	}

	if (true == m_bAllowCPUAccess)
	{
		// 메인 버퍼는 CPU와 Access 하지 않는다. UAV, SRV 뷰만 가질 뿐. 데이터 바인딩 전용
		// 쓰기, 읽기 전용 버퍼들은 Map/UnMap 전용

		// 쓰기 전용 버퍼에 데이터를 쓰고 메인 버퍼로 데이터를 옮긴다.(copy, GPU에서는 매우 값쌈.)
		// 메인 버퍼에 든 데이터를 읽기 전용 버퍼로 옮기고(copy), 데이터를 CPU로 읽어온다.
		
		// Write Buffer
		// CPU의 데이터를 GPU에 쓴다.
		// 아래 두 옵션은 런타임 중에 GPU로 메모리 복사가 가능한 옵션.
		tDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;  // GPU로 보낼 버퍼(데이터)의 내용을 CPU가 직접 채울 수 있음 ㅇㅇ
		tDesc.Usage = D3D11_USAGE_DYNAMIC; // CPU 에서 쓰기가 가능.
		tDesc.BindFlags = 0;
		tDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
		if (FAILED(DEVICE->CreateBuffer(&tDesc, nullptr, m_SB_Write.GetAddressOf())))
		{
			assert(nullptr);
			return E_FAIL;
		}
		//SET_D3D_DEBUG_NAME(m_SB_Write, GetName() + L"_Write");

		// Read Buffer
		// GPU의 데이터를 -> CPU가 읽는다. (그럴 수 있는 버퍼)
		tDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
		tDesc.Usage = D3D11_USAGE_DEFAULT;
		//tDesc.BindFlags = (WriteBuffer와 동일, Desc 재활용)
		if (FAILED(DEVICE->CreateBuffer(&tDesc, nullptr, m_SB_Read.GetAddressOf())))
		{
			assert(nullptr);
			return E_FAIL;
		}
		//SET_D3D_DEBUG_NAME(m_SB_Read, GetName() + L"_Read");
	}

	return S_OK;
}

void CStructuredBuffer::UpdateData(UINT _RegisterNum)
{
	m_SRV_RegisterNum = _RegisterNum;
	CONTEXT->VSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
	CONTEXT->HSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
	CONTEXT->DSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
	CONTEXT->GSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
	CONTEXT->PSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
}

void CStructuredBuffer::UpdateData_CS_SRV(UINT _RegisterNum)
{
	m_SRV_RegisterNum = _RegisterNum;
	CONTEXT->CSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
}

void CStructuredBuffer::UpdateData_CS_UAV(UINT _RegisterNum)
{
	m_UAV_RegisterNum = _RegisterNum;
	CONTEXT->CSSetUnorderedAccessViews(_RegisterNum, 1, m_UAV.GetAddressOf(), nullptr);
}

void CStructuredBuffer::Clear_SRV()
{
	ID3D11ShaderResourceView* pSRV = nullptr;
	CONTEXT->VSSetShaderResources(m_SRV_RegisterNum, 1, &pSRV);
	CONTEXT->HSSetShaderResources(m_SRV_RegisterNum, 1, &pSRV);
	CONTEXT->DSSetShaderResources(m_SRV_RegisterNum, 1, &pSRV);
	CONTEXT->GSSetShaderResources(m_SRV_RegisterNum, 1, &pSRV);
	CONTEXT->PSSetShaderResources(m_SRV_RegisterNum, 1, &pSRV);
	CONTEXT->CSSetShaderResources(m_SRV_RegisterNum, 1, &pSRV);
}

void CStructuredBuffer::Clear_UAV()
{
	ID3D11UnorderedAccessView* pUAV = nullptr;
	CONTEXT->CSSetUnorderedAccessViews(m_UAV_RegisterNum, 1, &pUAV, nullptr);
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

	// 쓰기 전용 버퍼에 cpu데이터를 쓰기.

	// 구조체 사이즈, 개수가 0이라면 세팅이 되지 않았거나 데이터가 없는 상태임
	// 버퍼에 뭔가 쓰고 옮길 필요 없음
	if (0 == m_ElementSize || 0 == _ElementCount)
		return;

	// m_SB_Write가 nullptr이라는 건
	// ElementSize, ElementCount가 0일 확률이 높음
	// 체크하시오
	D3D11_MAPPED_SUBRESOURCE tSub = {};
	CONTEXT->Map(m_SB_Write.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &tSub);
	memcpy(tSub.pData, _SysMem, m_ElementSize * _ElementCount); // tSub.pData가 Write버퍼(GPU)에 담기는 임시 주소, 
	CONTEXT->Unmap(m_SB_Write.Get(), 0); // UnMap할 때 실질적으로 Write버퍼로 데이터가 옮겨짐.

	// Write Buffer -> Main Buffer
	CONTEXT->CopyResource(m_SB.Get(), m_SB_Write.Get()); // Write버퍼에 CPU의 데이터가 써지고, 그걸 Main버퍼로 옮긴다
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
	CONTEXT->Map(m_SB_Read.Get(), 0, D3D11_MAP_READ, 0, &tSub); // Read버퍼에 담긴 내용을 (CPU)Dest로 보내기 위해 Map
	memcpy(_Dest, tSub.pData, m_ElementSize * _ElementCount); //tSub.pData는 Dest로 가기 위한 임시 데이터 주소
	CONTEXT->Unmap(m_SB_Read.Get(), 0); // UnMap할 때 실질적으로 Dest에 데이터가 옮겨짐.
}
