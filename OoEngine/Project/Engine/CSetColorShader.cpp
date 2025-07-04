#include "pch.h"
#include "CSetColorShader.h"

CSetColorShader::CSetColorShader()
	: CComputeShader(32, 32, 1)
	, targetTexture(nullptr)
{
}

CSetColorShader::~CSetColorShader()
{
}

int CSetColorShader::UpdateData()
{ 
	if (nullptr == targetTexture || nullptr == targetTexture->GetUAV())
	{
		return E_FAIL;
	}

	targetTexture->UpdateData_CS_UAV(0);
	m_ConstBuffer.v4Arr[0] = clearColor;
	m_ConstBuffer.v2Arr[0] = Vec2((UINT)targetTexture->GetWidth(), (UINT)targetTexture->GetHeight());

	return S_OK;
}

void CSetColorShader::Clear()
{
	targetTexture->Clear_CS_UAV(0);
}

void CSetColorShader::CalculateGroupCount()
{
	m_GroupX = (UINT)targetTexture->GetWidth() / m_ThreadsPerGroupX;
	(UINT)targetTexture->GetWidth() % m_ThreadsPerGroupX ? m_GroupX += 1 : m_GroupX;

	m_GroupY = (UINT)targetTexture->GetHeight() / m_ThreadsPerGroupY;
	(UINT)targetTexture->GetHeight() % m_ThreadsPerGroupY ? m_GroupY += 1 : m_GroupY;

	m_GroupZ = 1;
}
