#include "pch.h"
#include "CAssetMgr.h"

//#include "CMesh.h"
//#include "CGraphicsShader.h"
//#include "CMaterial.h"

#include "CSetColorShader.h"
#include "CParticleUpdateShader.h"

CAssetMgr::CAssetMgr()
	: m_AssetChanged(false)
{

}

CAssetMgr::~CAssetMgr()
{
}

void CAssetMgr::init()
{
	CreateDefaultMesh();
	CreateDefaultGraphicsShader();
	CreateDefaultComputeShader();
	CreateDefaultMaterial();
}

void CAssetMgr::CreateDefaultMesh()
{
	Ptr<CMesh> pMesh = nullptr;

	// ===========
	// Point Mesh
	// ===========

	Vtx p = {};
	p.vPos = Vec3(0.f, 0.f, 0.f);
	p.vColor = Vec4(1.f, 1.f, 1.f, 1.f);
	p.vUV = Vec2(0.f, 0.f);
	UINT idx = 0;

	pMesh = new CMesh(true);
	pMesh->SetName(L"PointMesh");
	pMesh->Create(&p, 1, &idx, 1);
	AddAsset<CMesh>(L"PointMesh", pMesh);

	// ==========
	// Rect Mesh
	// ==========

	//   0(Red)-- 1(Blue)	     
	//    |   \   |	     
	//   3(G)---- 2(Magenta)  
	Vtx arrVtx[4] = {};

	arrVtx[0].vPos = Vec3(-0.5f, 0.5f, 0.f);
	arrVtx[0].vColor = Vec4(1.f, 0.f, 0.f, 1.f);
	arrVtx[0].vUV = Vec2(0.f, 0.f);

	arrVtx[1].vPos = Vec3(0.5f, 0.5f, 0.f);
	arrVtx[1].vColor = Vec4(0.f, 0.f, 1.f, 1.f);
	arrVtx[1].vUV = Vec2(1.f, 0.f);

	arrVtx[2].vPos = Vec3(0.5f, -0.5f, 0.f);
	arrVtx[2].vColor = Vec4(1.f, 0.f, 1.f, 1.f);
	arrVtx[2].vUV = Vec2(1.f, 1.f);

	arrVtx[3].vPos = Vec3(-0.5f, -0.5f, 0.f);
	arrVtx[3].vColor = Vec4(0.f, 1.f, 0.f, 1.f);
	arrVtx[3].vUV = Vec2(0.f, 1.f);

	// 인덱스
	UINT arrIdx[6] = {};
	arrIdx[0] = 0;
	arrIdx[1] = 1;
	arrIdx[2] = 2;

	arrIdx[3] = 0;
	arrIdx[4] = 2;
	arrIdx[5] = 3;

	pMesh = new CMesh(true);
	pMesh->SetName(L"RectMesh");
	pMesh->Create(arrVtx, 4, arrIdx, 6);

	AddAsset<CMesh>(pMesh->GetName(), pMesh);

	// ==================
	// Debug Rect Mesh (Topology LineStrip 용도)
	// ==================

	//   0(Red)-- 1(Blue)	     
	//    |       |	     
	//   3(G)---- 2(Magenta) 

	arrIdx[0] = 0;	
	arrIdx[1] = 1;	
	arrIdx[2] = 2;	
	arrIdx[3] = 3; 	
	arrIdx[4] = 0;

	pMesh = new CMesh(true);
	pMesh->SetName(L"RectMesh_Debug");
	pMesh->Create(arrVtx, 4, arrIdx, 5);
	AddAsset<CMesh>(pMesh->GetName(), pMesh);

	// ============
	// Circle Mesh
	// =============
	vector<Vtx> vecVtx;
	vector<UINT> vecIdx;
	Vtx v;

	// 중심 점
	v.vPos = Vec3(0.f, 0.f, 0.f);
	v.vColor = Vec4(1.f, 1.f, 1.f, 1.f);
	v.vUV = Vec2(0.5f, 0.5f);
	vecVtx.push_back(v);

	UINT iSlice = 40;
	float fTheta = 0.f;
	float fRadius = 0.5f;

	for (int i = 0; i <= iSlice; ++i)
	{
		fTheta = (XM_2PI / iSlice) * i;

		v.vPos = Vec3(fRadius * cosf(fTheta), fRadius * sinf(fTheta), 0.f);
		v.vColor = Vec4(1.f, 1.f, 1.f, 1.f);
		v.vUV = Vec2(0.f, 0.f);

		vecVtx.push_back(v);
	}

	for (int i = 0; i < iSlice; ++i)
	{
		vecIdx.push_back(0);
		vecIdx.push_back(i + 2);
		vecIdx.push_back(i + 1);
	}

	pMesh = new CMesh(true);
	pMesh->SetName(L"CircleMesh");
	pMesh->Create(vecVtx.data(), (UINT)vecVtx.size(), vecIdx.data(), (UINT)vecIdx.size());
	AddAsset<CMesh>(pMesh->GetName(), pMesh);

	// ===================
	// Debug용 Circle Mesh
	// ===================
	vecIdx.clear();
	for (int i = 1; i < vecVtx.size(); ++i)
	{
		vecIdx.push_back(i);
	}

	pMesh = new CMesh(true);
	pMesh->SetName(L"CircleMesh_Debug");
	pMesh->Create(vecVtx.data(), (UINT)vecVtx.size(), vecIdx.data(), (UINT)vecIdx.size());
	AddAsset<CMesh>(pMesh->GetName(), pMesh);
	vecVtx.clear();
	vecIdx.clear();

	// ==================
	// Debug용 Cross Mesh
	// ==================
	v.vPos = Vec3(0.f, 0.5f, 0.f);
	v.vUV = Vec2(0.f, 0.f);
	v.vColor = Vec4(0.f, 1.f, 0.f, 1.f);
	vecVtx.push_back(v);

	v.vPos = Vec3(0.f, -0.5f, 0.f);
	vecVtx.push_back(v);

	v.vPos = Vec3(-0.5f, 0.f, 0.f);
	vecVtx.push_back(v);

	v.vPos = Vec3(0.5f, 0.f, 0.f);
	vecVtx.push_back(v);

	vecIdx.push_back(0); vecIdx.push_back(1);
	vecIdx.push_back(2); vecIdx.push_back(3);

	pMesh = new CMesh(true);
	pMesh->SetName(L"CrossMesh");
	pMesh->Create(vecVtx.data(), (UINT)vecVtx.size(), vecIdx.data(), (UINT)vecIdx.size());
	AddAsset<CMesh>(pMesh->GetName(), pMesh);
	vecVtx.clear();
	vecIdx.clear();
}

void CAssetMgr::CreateDefaultGraphicsShader()
{
	// ==============
	// Std 2D Shader
	// ==============
	Ptr<CGraphicsShader> pShader = nullptr;

	pShader = new CGraphicsShader;
	pShader->SetName(L"Std2DShader");
	pShader->CreateVertexShader(L"std2d_VS.hlsl", "main");
	pShader->CreatePixelShader(L"std2d_PS.hlsl", "main");

	pShader->SetRSType(RS_TYPE::CULL_NONE);
	pShader->SetDSType(DS_TYPE::LESS);
	//pShader->SetBSType(BS_TYPE::ALPHA_BLEND);
	pShader->SetBSType(BS_TYPE::DEFAULT);
	pShader->SetDomain(SHADER_DOMAIN::DOMAIN_MASKED);

	//pShader->AddScalarParam(L"Red", SCALAR_PARAM::INT_0);
	//pShader->AddScalarParam(L"Blue", SCALAR_PARAM::VEC2_0);
	//pShader->AddTexParam(L"Test", TEX_PARAM::TEX_0);

	AddAsset<CGraphicsShader>(pShader->GetName(), pShader);
	wstring path = CPathMgr::GetContentPath() + pShader->GetRelativeShaderDataPath();
	//path += L"shaderData\\Std2DShader.shaderdata";
	//pShader->Save(path);


	// ========================
	// Std 2D AlphaBlend Shader
	// ========================
	pShader = new CGraphicsShader;
	pShader->SetName(L"Std2DAlphaBlendShader");
	pShader->CreateVertexShader(L"std2d_VS.hlsl", "main");
	pShader->CreatePixelShader(L"std2d_AlphaBlend_PS.hlsl", "main");

	pShader->SetRSType(RS_TYPE::CULL_NONE);
	pShader->SetDSType(DS_TYPE::LESS);
	pShader->SetBSType(BS_TYPE::ALPHA_BLEND);
	pShader->SetDomain(SHADER_DOMAIN::DOMAIN_TRANSPARENT);

	AddAsset<CGraphicsShader>(pShader->GetName(), pShader);
	path = CPathMgr::GetContentPath() + pShader->GetRelativeShaderDataPath();
	//path += L"shaderData\\Std2DAlphaBlendShader.shaderdata";
	//pShader->Save(path);

	// ==================
	// Debug Shape Shader
	// ==================
	pShader = new CGraphicsShader;
	pShader->SetName(L"DebugShader");
	pShader->CreateVertexShader(L"debug_VS.hlsl", "main");
	pShader->CreatePixelShader(L"debug_PS.hlsl", "main");

	pShader->SetTopology(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);

	pShader->SetRSType(RS_TYPE::CULL_NONE);
	pShader->SetBSType(BS_TYPE::DEFAULT);
	pShader->SetDSType(DS_TYPE::NO_TEST_NO_WRITE);
	pShader->SetDomain(SHADER_DOMAIN::DOMAIN_DEBUG);

	AddAsset<CGraphicsShader>(pShader->GetName(), pShader);
	path = CPathMgr::GetContentPath() + pShader->GetRelativeShaderDataPath();
	//path += L"shaderData\\DebugShader.shaderdata";
	//pShader->Save(path);


	// ===============
	// TileMap Shader
	// ===============
	pShader = new CGraphicsShader;
	pShader->SetName(L"TileMapShader");
	pShader->CreateVertexShader(L"TileMap_VS.hlsl", "main");
	pShader->CreatePixelShader(L"TileMap_PS.hlsl", "main");

	pShader->SetRSType(RS_TYPE::CULL_NONE);
	pShader->SetDSType(DS_TYPE::LESS);
	pShader->SetBSType(BS_TYPE::DEFAULT);
	pShader->SetDomain(SHADER_DOMAIN::DOMAIN_MASKED);

	AddAsset<CGraphicsShader>(pShader->GetName(), pShader);
	path = CPathMgr::GetContentPath() + pShader->GetRelativeShaderDataPath();
	//path += L"shaderData\\TileMapShader.shaderdata";
	//pShader->Save(path);


	// ======================
	// Particle Render Shader
	// ======================
	pShader = new CGraphicsShader;
	pShader->SetName(L"ParticleRenderShader");
	pShader->CreateVertexShader(L"particle_VS.hlsl", "main");
	pShader->CreatePixelShader(L"particle_PS.hlsl", "main");
	pShader->CreateGeometryShader(L"particle_GS.hlsl", "main");

	pShader->SetRSType(RS_TYPE::CULL_NONE);
	pShader->SetDSType(DS_TYPE::NO_WRITE); // 파티클 자신은 깊이를 남기지 않을 것(기록 X), 렌더될 때 테스트는 진행
	pShader->SetBSType(BS_TYPE::ALPHA_BLEND);
	pShader->SetDomain(SHADER_DOMAIN::DOMAIN_TRANSPARENT);
	pShader->SetTopology(D3D11_PRIMITIVE_TOPOLOGY_POINTLIST); // PointMesh와 관련

	AddAsset<CGraphicsShader>(pShader->GetName(), pShader);
	path = CPathMgr::GetContentPath() + pShader->GetRelativeShaderDataPath();
	//path += L"shaderData\\ParticleRenderShader.shaderdata";
	//pShader->Save(path);


	// =========================================
	// Post Process Shader - Filter - Distortion
	// =========================================
	pShader = new CGraphicsShader;
	pShader->SetName(L"PP_DistortionShader");
	pShader->CreateVertexShader(L"PP_Distortion_VS.hlsl", "main");
	pShader->CreatePixelShader(L"PP_Distortion_PS.hlsl", "main");

	//pShader->SetRSType(RS_TYPE::CULL_NONE);
	pShader->SetDSType(DS_TYPE::NO_TEST_NO_WRITE);
	//pShader->SetBSType(BS_TYPE::ALPHA_BLEND);
	pShader->SetDomain(SHADER_DOMAIN::DOMAIN_POSTPROCESS);

	pShader->AddTexParam(L"Noise Texture", TEX_PARAM::TEX_1);

	AddAsset<CGraphicsShader>(pShader->GetName(), pShader);
	path = CPathMgr::GetContentPath() + pShader->GetRelativeShaderDataPath();
	//path += L"shaderData\\PP_DistortionShader.shaderdata";
	//pShader->Save(path);


	//TODO 쉐이더를 추가할 땐, 
	//TODO 꼭 Shader->Save를 한 번 진행해 ShaderData를 만들고 
	//TODO 그 후, Shader->Save 코드를 지우세용
}

void CAssetMgr::CreateDefaultComputeShader()
{
	Ptr<CComputeShader> pShader = nullptr;

	// ========================
	// Set Color Compute Shader
	// ========================
	pShader = new CSetColorShader;
	pShader->SetName(L"SetColorShader");
	pShader->CreateComputeShader(L"SetColor_CS.hlsl", "main");

	AddAsset<CComputeShader>(pShader->GetName(), pShader);
	wstring path = CPathMgr::GetContentPath() + pShader->GetRelativeShaderDataPath();
	//path += L"shaderData\\SetColorShader.shaderdata";
	//pShader->Save(path);

	// ====================================
	// Particle Update(Tick) Compute Shader
	// ====================================
	pShader = new CParticleUpdateShader;
	pShader->SetName(L"ParticleUpdateShader");
	pShader->CreateComputeShader(L"ParticleUpdate_CS.hlsl", "main");

	AddAsset<CComputeShader>(pShader->GetName(), pShader);
	path = CPathMgr::GetContentPath() + pShader->GetRelativeShaderDataPath();
	//path += L"shaderData\\ParticleUpdateShader.shaderdata";
	//pShader->Save(path);

	//TODO 쉐이더를 추가할 땐, 
	//TODO 꼭 Shader->Save를 한 번 진행해 ShaderData를 만들고 
	//TODO 그 후, Shader->Save 코드를 지우세용
}

void CAssetMgr::CreateDefaultMaterial()
{
	Ptr<CMaterial> pMtrl = nullptr;

	// ================
	// Std 2D Material
	// ================
	pMtrl = new CMaterial(true);
	pMtrl->SetName(L"Std2DMtrl");
	pMtrl->SetShader(FindAsset<CGraphicsShader>(L"Std2DShader"));

	AddAsset<CMaterial>(pMtrl->GetName(), pMtrl);

	// ======================
	// Std 2D Effect Material
	// ======================
	pMtrl = nullptr;
	pMtrl = new CMaterial(true);
	pMtrl->SetName(L"Std2DAlphaBlendMtrl");
	pMtrl->SetShader(FindAsset<CGraphicsShader>(L"Std2DAlphaBlendShader"));

	AddAsset<CMaterial>(pMtrl->GetName(), pMtrl);

	// ===============
	// Debug Material
	// ===============
	pMtrl = new CMaterial(true);
	pMtrl->SetName(L"DebugMtrl");
	pMtrl->SetShader(FindAsset<CGraphicsShader>(L"DebugShader"));

	AddAsset<CMaterial>(pMtrl->GetName(), pMtrl);

	// ===================
	// Background Material
	// ===================
	pMtrl = new CMaterial(true);
	pMtrl->SetName(L"BackgroundMtrl");
	pMtrl->SetShader(FindAsset<CGraphicsShader>(L"Std2DShader"));

	AddAsset<CMaterial>(pMtrl->GetName(), pMtrl);

	// ===================
	// TileMap Material
	// ===================
	pMtrl = new CMaterial(true);
	pMtrl->SetName(L"TileMapMtrl");
	pMtrl->SetShader(FindAsset<CGraphicsShader>(L"TileMapShader"));

	AddAsset<CMaterial>(pMtrl->GetName(), pMtrl);

	// ===================
	// Particle Material
	// ===================
	pMtrl = new CMaterial(true);
	pMtrl->SetName(L"ParticleMtrl");
	pMtrl->SetShader(FindAsset<CGraphicsShader>(L"ParticleRenderShader"));

	AddAsset<CMaterial>(pMtrl->GetName(), pMtrl);

	// =================================
	// PostProcess - Distortion Material
	// =================================
	pMtrl = new CMaterial(true);
	pMtrl->SetName(L"PP_DistortionMtrl");
	pMtrl->SetShader(FindAsset<CGraphicsShader>(L"PP_DistortionShader"));

	AddAsset<CMaterial>(pMtrl->GetName(), pMtrl);
}

void CAssetMgr::GetAssetNames(ASSET_TYPE _Type, vector<string>& _vec)
{
	for (const auto& pair : m_mapAssets[(UINT)_Type])
	{
		_vec.push_back(string(pair.first.begin(), pair.first.end()));
	}
}

Ptr<CTexture> CAssetMgr::CreateTexture(const wstring& _strKey, UINT _Width, UINT _Height, DXGI_FORMAT _Format, UINT _BindFlag, D3D11_USAGE _Usage)
{
	Ptr<CTexture> pTex = FindAsset<CTexture>(_strKey);

	if (nullptr != pTex)
	{
		return pTex;
	}

	pTex = new CTexture;

	if (FAILED(pTex->Create(_Width, _Height, _Format, _BindFlag, _Usage)))
	{
		MessageBox(nullptr, _strKey.c_str(), L" : Failed to Create Texture.", MB_OK);
		//MessageBox(nullptr, L"텍스쳐 생성 실패", L"리소스 생성 실패", MB_OK);
		return nullptr;
	}

	pTex->SetKey(_strKey);
	m_mapAssets[(UINT)ASSET_TYPE::TEXTURE].insert(make_pair(_strKey, pTex.Get()));
	return pTex;
}

Ptr<CTexture> CAssetMgr::CreateTexture(const wstring& _strKey, ComPtr<ID3D11Texture2D> _Texture2D)
{
	Ptr<CTexture> pTex = FindAsset<CTexture>(_strKey);

	if (nullptr != pTex)
	{
		return pTex;
	}

	pTex = new CTexture;

	if (FAILED(pTex->Create(_Texture2D)))
	{
		MessageBox(nullptr, _strKey.c_str(), L" : Failed to Create Texture.", MB_OK);
		//MessageBox(nullptr, L"텍스쳐 생성 실패", L"리소스 생성 실패", MB_OK);
		return nullptr;
	}

	pTex->SetKey(_strKey);
	m_mapAssets[(UINT)ASSET_TYPE::TEXTURE].insert(make_pair(_strKey, pTex.Get()));
	return pTex;
}

Ptr<CTexture> CAssetMgr::CreateAtlasTexture(const wstring& _strKey, vector<Ptr<CTexture>> _vecTex, Vec2 _unitSize, UINT _Width, UINT _Height, DXGI_FORMAT _Format, UINT _BindFlag, D3D11_USAGE _Usage)
{
	Ptr<CTexture> pTex = FindAsset<CTexture>(_strKey);

	if (nullptr != pTex)
	{
		return pTex;
	}

	pTex = new CTexture;

	if (FAILED(pTex->CreateAtlas(_vecTex, _unitSize, _Width, _Height, _Format, _BindFlag, _Usage)))
	{
		MessageBox(nullptr, _strKey.c_str(), L" : Failed to Create Texture.", MB_OK);
		//MessageBox(nullptr, L"텍스쳐 생성 실패", L"리소스 생성 실패", MB_OK);
		return nullptr;
	}

	pTex->SetKey(_strKey);
	m_mapAssets[(UINT)ASSET_TYPE::TEXTURE].insert(make_pair(_strKey, pTex.Get()));
	return pTex;
}

void CAssetMgr::ReleaseAsset(ASSET_TYPE _type, const wstring& _strKey)
{
	map<wstring, Ptr<CAsset>>::iterator iter = m_mapAssets[(UINT)_type].find(_strKey);

	assert(iter != m_mapAssets[(UINT)_type].end());

	m_mapAssets[(UINT)_type].erase(iter);

	m_AssetChanged = true;
}