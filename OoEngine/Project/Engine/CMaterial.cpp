#include "pch.h"
#include "CMaterial.h"

#include "CDevice.h"
#include "CConstBuffer.h"

#include "CGraphicsShader.h"
#include "CTexture.h"

CMaterial::CMaterial()
	: CAsset(ASSET_TYPE::MATERIAL)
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