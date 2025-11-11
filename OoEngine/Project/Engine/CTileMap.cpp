#include "pch.h"
#include "CTileMap.h"
#include "CDevice.h"
#include "CStructuredBuffer.h"
#include "CAssetMgr.h"
#include "CRenderMgr.h"
#include "components.h"

CTileMap::CTileMap()
	: CRenderComponent(COMPONENT_TYPE::TILEMAP)
	, m_Column(1)
	, m_Row(1)
	, m_TileSize(32.f,32.f)
	, m_CapturedTexMaxResolution(2048, 2048)
{
	SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh"));
	SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"TileMapMtrl"));

	m_TileMapBuffer = new CStructuredBuffer;
	m_TileMapBuffer->SetAllowCPUAccess(true);
}

CTileMap::CTileMap(const CTileMap& _Other)
	: CRenderComponent(_Other)
	, m_Column(_Other.m_Column)
	, m_Row(_Other.m_Row)
	, m_TileSize(_Other.m_TileSize)
	, m_AtlasTex(_Other.m_AtlasTex)
	, m_AtlasMaxColumn(_Other.m_AtlasMaxColumn)
	, m_AtlasMaxRow(_Other.m_AtlasMaxRow)
	, m_AtlasTileSize(_Other.m_AtlasTileSize)
	, m_AtlasResolution(m_AtlasResolution)
	, m_vecTileInfo(m_vecTileInfo)
	, m_TileMapBuffer(nullptr)
{
	// m_TileMapBuffer = new CStructuredBuffer(*_Other.m_TileMapBuffer);
	m_TileMapBuffer = new CStructuredBuffer;
	m_TileMapBuffer->Create(sizeof(tTileInfo), m_vecTileInfo.size(), SB_TYPE::READ_ONLY, true, m_vecTileInfo.data());
}

CTileMap::~CTileMap()
{
	delete m_TileMapBuffer;
}

void CTileMap::SetGridCount(UINT _Column, UINT _Row)
{
	m_Column = _Column;
	m_Row = _Row;

	// 그리드 개수가 바뀌면 크기도 바뀌어야 하므로 다시 세팅
	Transform()->SetRelativeScale(Vec3(m_Column * m_TileSize.x, m_Row * m_TileSize.y, 1.f));

	m_vecTileInfo.clear();
	m_vecTileInfo.resize(m_Column * m_Row);

	////! TileMap StructuredBuffer Test
	//for (int i = 0; i < m_vecTileInfo.size(); ++i)
	//{
	//	m_vecTileInfo[i].renderTileIdx = i % (m_AtlasMaxRow * m_AtlasMaxColumn);
	//}

	GetMaterial()->SetScalarParam(VEC2_2, Vec2(m_Column, m_Row));
}

void CTileMap::SetTileSize(Vec2 _CellSize)
{
	m_TileSize = _CellSize;

	// 렌더될 타일의 한 칸 크기 * 각각 Column, Row --> 타일맵 GO의 전체 크기
	Transform()->SetRelativeScale(Vec3(m_Column* m_TileSize.x, m_Row* m_TileSize.y, 1.f ));
}

void CTileMap::SetAtlasTex(Ptr<CTexture> _atlasTex)
{
	m_AtlasTex = _atlasTex;

	if(nullptr != m_AtlasTex)
	{
		m_AtlasResolution = Vec2(m_AtlasTex->GetWidth(), m_AtlasTex->GetHeight()); // 해상도 세팅
		SetAtlasTileSize(m_AtlasResolution); // 기본으로 Max Column, Row를 ( 1,1 ) 로 세팅하기 위함
	}
}

void CTileMap::SetAtlasTileSize(Vec2 _CellSize)
{
	assert(m_AtlasTex.Get());

	m_AtlasTileSize = _CellSize;

	// 아틀라스의 실제 크기(해상도)에서 아틀라스에서의 각 타일 한 칸의 크기(해상도 기준)를 나누어
	// 아틀라스에서의 가로, 세로 타일 개수를 알아내요.
	m_AtlasMaxColumn = m_AtlasTex->GetWidth() / m_AtlasTileSize.x;
	m_AtlasMaxRow = m_AtlasTex->GetHeight() / m_AtlasTileSize.y;
}

void CTileMap::UpdateData()
{
	Transform()->UpdateData(); // 위치 정보 업데이트

	GetMaterial()->SetTexParam(TEX_0, m_AtlasTex);
	GetMaterial()->SetScalarParam(VEC2_0, m_AtlasResolution);
	GetMaterial()->SetScalarParam(VEC2_1, m_AtlasTileSize);
	GetMaterial()->SetScalarParam(INT_0, m_AtlasMaxColumn);
	GetMaterial()->SetScalarParam(INT_1, m_AtlasMaxRow);
	GetMaterial()->SetScalarParam(INT_2, 0); //! Test Parameter, 타일 텍스처의 몇번째 조각을 가져올건지(인덱스)
	GetMaterial()->SetScalarParam(INT_3, 0); // Capture Mode : false
	GetMaterial()->UpdateData(); // 재질 정보 업데이트


	// 초기 세팅을 위한 Create
	// 초기에는 ElementSize가 세팅이 안 되어 있기 때문에 직접 Create 필요
	if (m_TileMapBuffer->GetElementCount() < m_vecTileInfo.size())
		m_TileMapBuffer->Create(sizeof(tTileInfo), m_vecTileInfo.size(), SB_TYPE::READ_ONLY, true, m_vecTileInfo.data());
	else
		m_TileMapBuffer->SetData(m_vecTileInfo.data(), m_vecTileInfo.size());
	m_TileMapBuffer->UpdateData(15);

}

void CTileMap::finaltick()
{
	if (CRenderMgr::GetInst()->IsDebugOption()) // 디버그 모드 활성화 상태
	{
		//TODO 추후, 그리드 모양으로 디버그 모양 바꾸기
		GamePlayStatic::DrawDebugCross(Transform()->GetWorldPos(), 20.f, Vec3(1.f, 0.f, 1.f), true);
	}
}

void CTileMap::render()
{
	UpdateData();

	GetMesh()->render();

	// TileMap Editor에서 this만을 렌더하기 위한 작업
	//TODO 레벨 State에 따라 분기처리가 필요할 것 같아요...
	if (true == m_bCapture)
	{
		CaptureToTexture();
	}
}

void CTileMap::SaveToFile(FILE* _File)
{
	// 0. Mesh, Mtrl 저장
	CRenderComponent::SaveToFile(_File);

	// 1. 타일 개수, 타일 한 칸 크기 저장
	fwrite(&m_Row, sizeof(UINT), 1, _File);
	fwrite(&m_Column, sizeof(UINT), 1, _File);
	fwrite(&m_TileSize, sizeof(Vec2), 1, _File);

	// 2. Atlas 텍스쳐, Atlas에서의 타일 한 칸의 크기 저장
	SaveAssetRef(m_AtlasTex, _File);
	fwrite(&m_AtlasTileSize, sizeof(Vec2), 1, _File);

	// 3. TileInfo 개수 저장
	size_t size = m_vecTileInfo.size();
	fwrite(&size, sizeof(size_t), 1, _File);

	// 4. TileInfo 저장
	for (size_t i = 0; i < m_vecTileInfo.size(); ++i)
	{
		fwrite(&m_vecTileInfo[i], sizeof(tTileInfo), 1, _File);
	}
}

void CTileMap::LoadFromFile(FILE* _File)
{
	// 0. Mesh, Mtrl 로드
	CRenderComponent::LoadFromFile(_File);

	// 1. 타일 개수, 타일 한 칸 크기 로드
	fread(&m_Row, sizeof(UINT), 1, _File);
	fread(&m_Column, sizeof(UINT), 1, _File);
	fread(&m_TileSize, sizeof(Vec2), 1, _File);

	// 2. Atlas 텍스쳐, Atlas에서의 타일 한 칸의 크기 로드
	LoadAssetRef(m_AtlasTex, _File);
	SetAtlasTex(m_AtlasTex);
	fread(&m_AtlasTileSize, sizeof(Vec2), 1, _File);
	SetAtlasTileSize(m_AtlasTileSize);
	SetGridCount(m_Column, m_Row);

	// 3. TileInfo 개수 로드
	size_t size = 0;
	fread(&size, sizeof(size_t), 1, _File);

	// 4. TileInfo 로드
	for (size_t i = 0; i < size; ++i)
	{
		tTileInfo info = {};
		fread(&info, sizeof(tTileInfo), 1, _File);
		m_vecTileInfo.push_back(info);
	}
}

void CTileMap::PaintTileIdx(int _Row, int _Col, int _AtlasTexIdx)
{
	if (_Row < -1 || m_Row <= _Row || _Col < -1 || m_Column <= _Col)
	{
		return;
	}

	int idx = _Row * m_Column + _Col;
	m_vecTileInfo[idx].renderTileIdx = _AtlasTexIdx; // 해당 칸의 타일에 아틀라스 인덱스 세팅
}

void CTileMap::CaptureToTexture()
{
	// 1. 현재 타일맵 객체 자신을 캡쳐할 텍스쳐를 준비 (현재 타일맵 객체를 그릴 목적지 텍스쳐, 렌더타겟 등등)
	CheckCaptureTexture();
	
	// 2. 렌더타겟이 일시적으로 교체되어야 함. (m_CapturedTex에 타일맵 객체를 렌더링 할거임)
	ComPtr<ID3D11RenderTargetView> pRTV = nullptr;
	ComPtr<ID3D11DepthStencilView> pDSV = nullptr;
	CONTEXT->OMGetRenderTargets(1, pRTV.GetAddressOf(), pDSV.GetAddressOf()); // 기존에 세팅된 타겟을 알아냄.
	CONTEXT->OMSetRenderTargets(1, m_CapturedTex->GetRTV().GetAddressOf(), nullptr); // 타일맵 객체를 캡쳐할 텍스쳐를 렌더타겟으로 변경 세팅

	// ViewPort 설정 (CapturedTexture 크기로 설정해서 CapturedTexture를 다 렌더링 할 수 있도록 함)
	D3D11_VIEWPORT ViewportDesc = {};
	ViewportDesc.MinDepth = 0;
	ViewportDesc.MaxDepth = 1.f;
	ViewportDesc.TopLeftX = 0;
	ViewportDesc.TopLeftY = 0;
	ViewportDesc.Width = m_CapturedTex->GetWidth();
	ViewportDesc.Height = m_CapturedTex->GetHeight();
	CONTEXT->RSSetViewports(1, &ViewportDesc);

	
	// 3. 교체된 렌더타겟(CapturedTexture)에 타일맵 객체 렌더링을 진행한다.
	GetMaterial()->SetScalarParam(INT_3, 1); // Capture Mode : true
	GetMaterial()->UpdateData();
	GetMesh()->render();

	// 4. 렌더링이 끝난 후에는 다시 렌더타겟을 원래대로(전체화면) 돌려놔야 함. 뷰포트도!
	CONTEXT->OMSetRenderTargets(1, pRTV.GetAddressOf(), pDSV.Get()); // 원상복구

	ViewportDesc = {};
	ViewportDesc.MinDepth = 0;
	ViewportDesc.MaxDepth = 1.f;
	ViewportDesc.TopLeftX = 0;
	ViewportDesc.TopLeftY = 0;
	ViewportDesc.Width = CDevice::GetInst()->GetRenderResolution().x; // 원래 화면 전체 해상도로
	ViewportDesc.Height = CDevice::GetInst()->GetRenderResolution().y;
	CONTEXT->RSSetViewports(1, &ViewportDesc);
}

void CTileMap::CheckCaptureTexture()
{
	// 가로, 세로 타일 개수와 렌더될 타일 크기를 곱해 -> 만들 텍스쳐의 해상도를 구함.
	Vec2 vResolution = Vec2((float)m_Column * m_TileSize.x, (float)m_Row * m_TileSize.y);

	// 얼마나 줄여야 하는지 비율을 계산함.
	float scaleX = m_CapturedTexMaxResolution.x / vResolution.x;
	float scaleY = m_CapturedTexMaxResolution.y / vResolution.y;

	// 더 작은 쪽이 더 많이 줄여야 하는 쪽이기 때문에 
	// 더 작은 값을 줄일 비율로서 사용함.
	float scale = min(scaleX, scaleY);

	// Scale이 1보다 크다면, 이미 Max해상도보다 작다는 소리이기 때문에 -> 줄일 필요가 없음
	// Scale이 1보다 작은 경우는 Max해상도보다 큰 경우 -> 해상도에 비율을 곱해서 줄임.
	if (1.f > scale)
		vResolution *= scale;

	// 1. 텍스쳐가 존재하는지
	if (nullptr == m_CapturedTex)
	{
		// 2. 텍스쳐 생성!
		m_CapturedTex = new CTexture;
		m_CapturedTex->Create((UINT)vResolution.x, (UINT)vResolution.y,
			DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE);
	}
	else
	{
		// Captured Texture가 있지만, 만들어질 텍스쳐의 해상도보다 기존 텍스쳐가 작았다면 ? 
		// --> 타일 개수나 크기가 변해 Texture를 새로 만들어야 하는 상황
		if (vResolution.x > m_CapturedTex->GetWidth() || vResolution.y > m_CapturedTex->GetHeight())
		{
			// 2. 텍스쳐 다시 생성!
			m_CapturedTex = new CTexture;
			m_CapturedTex->Create((UINT)vResolution.x, (UINT)vResolution.y,
				DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE);
		}
	}
}


// ==================================================
// 헷갈리는 렌더타겟 개념 정리하기
// ==================================================

// 렌더타겟 : GPU가 렌더링 결과를 써 넣는 텍스쳐
// 렌더타겟 텍스쳐 : 그 실제 데이터 저장소 (Texture2D.. )
// OMSetRenderTargets() : GPU에게 이 텍스쳐에 그려라~ 명령
// 렌더링 : GPU가 세팅된 렌더타겟 텍스쳐에다 픽셀들을 채우는 과정

// 뷰포트 : 그릴 영역 (렌더타겟 텍스쳐의 크기와는 다른 것. 헷갈리지 말기)

// <<< 요약 >>>
// 렌더타겟은 GPU가 렌더링 결과를 출력할 텍스처다.
// OMSetRenderTargets()로 특정 텍스처를 렌더타겟으로 바인딩하면, 
// 이후 발생하는 모든 드로우콜의 픽셀 출력은 그 텍스처에 기록된다.
