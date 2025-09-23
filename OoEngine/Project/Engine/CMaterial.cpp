#include "pch.h"
#include "CMaterial.h"

#include "CDevice.h"
#include "CConstBuffer.h"

#include "CLevelMgr.h"
#include "CLevel.h"

#include "CGraphicsShader.h"
#include "CTexture.h"

CMaterial::CMaterial(bool _bEngine)
	: CAsset(ASSET_TYPE::MATERIAL, _bEngine)
	, m_MtrlConst{}
	, m_bDynamic(false)
{
}

CMaterial::~CMaterial()
{
}

Ptr<CMaterial> CMaterial::GetDynamicMtrl()
{
	Ptr<CMaterial> pMtrl = Clone();
	pMtrl->m_bDynamic = true; // shared의 사본 동적 재질 생성

	return pMtrl;
}

void CMaterial::UpdateData()
{
	if (nullptr == m_Shader)
		return;

	m_Shader->UpdateData();

	for (UINT i = 0; i < TEX_PARAM::END; ++i)
	{
		if (nullptr != m_arrTex[i])
		{
			m_arrTex[i]->UpdateData(i);
			m_MtrlConst.bTex[i] = 1; // bool ON
		}
		else
		{
			CTexture::Clear(i);
			m_MtrlConst.bTex[i] = 0; // bool OFF
		}
	}

	static CConstBuffer* pCB = GET_CONSTBUFFER(CB_TYPE::MATERIAL_CONST);
	pCB->SetData(&m_MtrlConst);
	pCB->UpdateData();
}

void* CMaterial::GetScalarParam(SCALAR_PARAM _Param)
{
	switch (_Param)
	{
	case INT_0:
	case INT_1:
	case INT_2:
	case INT_3:
		return &m_MtrlConst.iArr[_Param];
		break;
	case FLOAT_0:
	case FLOAT_1:
	case FLOAT_2:
	case FLOAT_3:
		return &m_MtrlConst.fArr[_Param - FLOAT_0];
		break;
	case VEC2_0:
	case VEC2_1:
	case VEC2_2:
	case VEC2_3:
		return &m_MtrlConst.v2Arr[_Param - VEC2_0];
		break;
	case VEC4_0:
	case VEC4_1:
	case VEC4_2:
	case VEC4_3:
		return &m_MtrlConst.v4Arr[_Param - VEC4_0];
		break;
	case MAT_0:
	case MAT_1:
	case MAT_2:
	case MAT_3:
		return &m_MtrlConst.matArr[_Param - MAT_0];
		break;
	}

	return nullptr;
}

int CMaterial::Save(const wstring& _strFilePath)
{
	// 동적재질이 아니어야 함.
	// 엔진 애셋도 아니어야 함. --> 저장/로드 가능
	assert(false == m_bDynamic && false == IsEngineAsset());

	SetRelativePath(CPathMgr::GetRelativePath(_strFilePath));

	FILE* pFile = nullptr;
	_wfopen_s(&pFile, _strFilePath.c_str(), L"wb");

	if (nullptr == pFile)
		return E_FAIL;

	// 머터리얼 상수 데이터 저장
	fwrite(&m_MtrlConst, sizeof(tMaterialConstBuffer), 1, pFile);

	// 애셋의 참조 정보들 저장
	SaveAssetRef(m_Shader, pFile);

	for (UINT i = 0; i < (UINT)TEX_PARAM::END; ++i)
	{
		SaveAssetRef(m_arrTex[i], pFile);
	}

	fclose(pFile);
	return S_OK;
}

int CMaterial::Load(const wstring& _strFilePath)
{
	// 동적재질이 아니어야 함.
	// 엔진 애셋도 아니어야 함. --> 저장/로드 가능
	assert(!m_bDynamic && !IsEngineAsset());

	FILE* pFile = nullptr;
	_wfopen_s(&pFile, _strFilePath.c_str(), L"rb");

	if (nullptr == pFile)
	{
		return E_FAIL;
	}

	// 머터리얼 상수 데이터 읽기
	fread(&m_MtrlConst, sizeof(tMaterialConstBuffer), 1, pFile);

	// 에셋의 참조 정보들 로드
	LoadAssetRef(m_Shader, pFile);

	for (UINT i = 0; i < (UINT)TEX_PARAM::END; ++i)
	{
		LoadAssetRef(m_arrTex[i], pFile);
	}

	fclose(pFile);
	return S_OK;
}

void CMaterial::SetShader(Ptr<CGraphicsShader> _Shader)
{
	bool bSave = false;

	CLevel* pCurLevel = CUR_LEVEL;
	if (m_Shader != _Shader
			&& false == IsEngineAsset() 
			&& false == m_bDynamic 
			&& LEVEL_STATE::STOP == pCurLevel->GetState())
	{
		bSave = true;
	}

	m_Shader = _Shader;

	if (bSave)
	{
		// TODO 다른 요소들도 변경되었을 때 Save할 수 있도록..... 
		Save(CPathMgr::GetContentPath() + GetRelativePath());
	}
}