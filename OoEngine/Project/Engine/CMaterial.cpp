#include "pch.h"
#include "CMaterial.h"

#include "CDevice.h"
#include "CConstBuffer.h"

#include "CGraphicsShader.h"
#include "CTexture.h"

CMaterial::CMaterial()
	: CAsset(ASSET_TYPE::MATERIAL)
	, m_MtrlConst{}
{
}

CMaterial::~CMaterial()
{
}

void CMaterial::UpdateData()
{
	//static CConstBuffer* pCB = GET_CONSTBUFFER(CB_TYPE::MATERIAL_CONST);
	//pCB->SetData(&m_MtrlConst);
	//pCB->UpdateData();

	//if (nullptr != m_Shader)
	//{
	//	m_Shader->UpdateData();
	//}
	
	// ------------------------------------

	if (nullptr == m_Shader)
		return;

	m_Shader->UpdateData();

	for (UINT i = 0; i < TEX_PARAM::END; ++i)
	{
		if (nullptr != m_arrTex[i])
		{
			m_arrTex[i]->UpdateData(i);
			m_MtrlConst.bTex[i] = 1;
		}
		else
		{
			CTexture::Clear(i);
			m_MtrlConst.bTex[i] = 0;
		}
	}

	static CConstBuffer* pCB = GET_CONSTBUFFER(CB_TYPE::MATERIAL_CONST);
	pCB->SetData(&m_MtrlConst);
	pCB->UpdateData();
}