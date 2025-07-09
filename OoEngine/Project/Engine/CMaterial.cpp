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
	Ptr<CMaterial> pMtrl = new CMaterial(*this);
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