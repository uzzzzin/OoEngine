#include "pch.h"
#include "CRenderComponent.h"

CRenderComponent::CRenderComponent(COMPONENT_TYPE _Type)
	: CComponent(_Type)
{
}

CRenderComponent::CRenderComponent(const CRenderComponent& _Other)
	: CComponent(_Other)
	, m_Mesh(_Other.m_Mesh)
	, m_CurMtrl(nullptr)
	, m_SharedMtrl(_Other.m_SharedMtrl)
	, m_DynamicMtrl(nullptr)
{
	// 원본 컴포넌트가 동적 재질을 가지고 있고, 현재 원본 컴포넌트가 그 동적재질을 사용중이라면
	if (nullptr != _Other.m_DynamicMtrl && _Other.m_DynamicMtrl == _Other.m_CurMtrl)
	{
		// 1. 복사되는 컴포넌트도 자신만의 동적재질을 가져야하고,
		GetDynamicMaterial();
		// 2. 원본 컴포넌트의 동적 재질 세팅값을 똑같이 그대로 받아와야 한다.
		m_DynamicMtrl = _Other.m_DynamicMtrl;
	}
	// 원본 컴포넌트가 현재 사용중인 재질이 Shared라면
	else if (nullptr != _Other.m_SharedMtrl && _Other.m_SharedMtrl == _Other.m_CurMtrl)
	{
		// 현재 재질을 (지금 사용중인)원본 컴포넌트의 Shared 재질로 복사해온다.
		m_CurMtrl = _Other.m_SharedMtrl;
	}
}

CRenderComponent::~CRenderComponent()
{
}

void CRenderComponent::SetMaterial(Ptr<CMaterial> _Mtrl)
{
	// 동적 재질을 받아와 세팅할 수 없어요.
	assert(!_Mtrl->IsDynamic()); // --> 동적 재질이라면 터짐

	m_CurMtrl = m_SharedMtrl = _Mtrl;

	// 재질이 변경되면 기존에 복사본 받아둔 DynamicMaterial 을 삭제한다.
	m_DynamicMtrl = nullptr;
}

Ptr<CMaterial> CRenderComponent::GetDynamicMaterial()
{
	if (nullptr == m_SharedMtrl) // SharedMtrl이 null이라면 렌더링 자체가 불가
		return nullptr;

	if (nullptr != m_DynamicMtrl) // DynamicMtrl을 이전에 생성한 적이 있다면 그걸 반환
	{ 
		m_CurMtrl = m_DynamicMtrl; // DynamicMtrl이 현재 Mtrl로 설정되어있지 않다면 설정도 해줘요.
		return m_DynamicMtrl;
	}

	// DynamicMtrl이 nullptr이었다면 동적재질을 만들어야 함.
	m_CurMtrl = m_DynamicMtrl = m_SharedMtrl->GetDynamicMtrl();
	return m_DynamicMtrl;
}

void CRenderComponent::RevertToSharedMaterial()
{
	m_CurMtrl = m_SharedMtrl;
	//m_DynamicMtrl = nullptr; 굳이 없어도 될 것 같음 --> 동적 재질 재사용
}

void CRenderComponent::begin()
{
	// Level Begin --> GameObject Begin 되면서
	// 인게임 들어가면서 저장해둔 기본 머터리얼 값을 Dynamic Material에 세팅.
	SetDefaultDynamicMtrlSetting();
}

void CRenderComponent::SaveToFile(FILE* _File)
{
	SaveAssetRef(m_Mesh, _File);
	SaveAssetRef(m_SharedMtrl, _File);

	//1.  Scalar Param 개수 저장
	size_t scalarCount = m_mapDynamicMtrlSettingScalarParam.size();
	fwrite(&scalarCount, sizeof(size_t), 1, _File);

	//2.  Scalar Param Enum, 해당 값 저장
	for (auto& [key, value] : m_mapDynamicMtrlSettingScalarParam)
	{
		fwrite(&key, sizeof(UINT), 1, _File);

		switch (key)
		{
		case INT_0:
		case INT_1:
		case INT_2:
		case INT_3:
		{
			int pValue = std::get<int>(value);
			fwrite(&pValue, sizeof(int), 1, _File);
		}
			break;

		case FLOAT_0:
		case FLOAT_1:
		case FLOAT_2:
		case FLOAT_3:
		{
			float pValue = std::get<float>(value);
			fwrite(&pValue, sizeof(float), 1, _File);
		}
			break;

		case VEC2_0:
		case VEC2_1:
		case VEC2_2:
		case VEC2_3:
		{
			Vec2 pValue = std::get<Vec2>(value);
			fwrite(&pValue, sizeof(Vec2), 1, _File);
		}
			break;
		case VEC4_0:
		case VEC4_1:
		case VEC4_2:
		case VEC4_3:
		{
			Vec4 pValue = std::get<Vec4>(value);
			fwrite(&pValue, sizeof(Vec4), 1, _File);
		}
			break;
		case MAT_0:
		case MAT_1:
		case MAT_2:
		case MAT_3:
		{
			Matrix pValue = std::get<Matrix>(value);
			fwrite(&pValue, sizeof(Matrix), 1, _File);
		}
			break;
		}
	}

	//3.  Texture Param 개수 저장
	size_t texCount = m_mapDynamicMtrlSettingTexParam.size();
	fwrite(&texCount, sizeof(size_t), 1, _File);

	//4.  Tex Param Enum, 해당 텍스쳐 저장
	for (auto& [key, value] : m_mapDynamicMtrlSettingTexParam)
	{
		fwrite(&key, sizeof(UINT), 1, _File);

		if (nullptr == value)
		{
			assert(true);
		}
		SaveAssetRef(value, _File);
	}
}

void CRenderComponent::LoadFromFile(FILE* _File)
{
	LoadAssetRef(m_Mesh, _File);
	LoadAssetRef(m_SharedMtrl, _File);

	SetMaterial(m_SharedMtrl);

	//1.  Scalar Param 개수 로드
	size_t scalarCount = 0;
	fread(&scalarCount, sizeof(size_t), 1, _File);

	//2.  Scalar Param Enum, 해당 값 로드, 맵에 넣기
	for (size_t i = 0; i < scalarCount; ++i)
	{
		SCALAR_PARAM paramType;
		fread(&paramType, sizeof(UINT), 1, _File);

		switch (paramType)
		{
		case INT_0:
		case INT_1:
		case INT_2:
		case INT_3:
		{
			int value;
			fread(&value, sizeof(int), 1, _File);
			SetDynamicMtrlScalarParam(paramType, value);
		}
		break;

		case FLOAT_0:
		case FLOAT_1:
		case FLOAT_2:
		case FLOAT_3:
		{
			float value;
			fread(&value, sizeof(float), 1, _File);
			SetDynamicMtrlScalarParam(paramType, value);
		}
		break;

		case VEC2_0:
		case VEC2_1:
		case VEC2_2:
		case VEC2_3:
		{
			Vec2 value;
			fread(&value, sizeof(Vec2), 1, _File);
			SetDynamicMtrlScalarParam(paramType, value);
		}
		break;
		case VEC4_0:
		case VEC4_1:
		case VEC4_2:
		case VEC4_3:
		{
			Vec4 value;
			fread(&value, sizeof(Vec4), 1, _File);
			SetDynamicMtrlScalarParam(paramType, value);
		}
		break;
		case MAT_0:
		case MAT_1:
		case MAT_2:
		case MAT_3:
		{
			Matrix value;
			fread(&value, sizeof(Matrix), 1, _File);
			SetDynamicMtrlScalarParam(paramType, value);
		}
		break;
		}
	}

	//3.  Texture Param 개수 로드
	size_t texCount = 0;
	fread(&texCount, sizeof(size_t), 1, _File);

	//4.  Tex Param Enum, 해당 텍스쳐 로드, 맵에 넣기
	for(size_t i = 0; i < texCount; ++i)
	{
		TEX_PARAM paramType;
		fread(&paramType, sizeof(UINT), 1, _File);
		
		Ptr<CTexture> pTex;
		LoadAssetRef(pTex, _File);

		SetDynamicMtrlTexParam(paramType, pTex);
	}
}

void CRenderComponent::SetDefaultDynamicMtrlSetting()
{
	assert(nullptr != GetDynamicMaterial()); // DynamicMaterial이 없다뇨?

	// Dynamic Material에 Scalar Param을 세팅.
	for (auto& [key, value] : m_mapDynamicMtrlSettingScalarParam)
	{
		GetDynamicMaterial()->SetScalarParam(key, value);
	}

	// Dynamic Material에 Texture Param을 세팅.
	for (auto& [key, value] : m_mapDynamicMtrlSettingTexParam)
	{
		GetDynamicMaterial()->SetTexParam(key, value);
	}
}

void CRenderComponent::SetDynamicMtrlTexParam(TEX_PARAM _ParamType, Ptr<CTexture> _tex)
{
	if (false == HaveDynamicMtrlTexParam(_ParamType))
	{
		// 기존에 없었던 타입이 추가되면, 새로 맵에 삽입
		m_mapDynamicMtrlSettingTexParam.insert({ _ParamType, _tex });
	}
	else
	{
		// 기존에 있던 타입이었다면, 해당 타입의 값을 변경
		//iter->second = _value;
		m_mapDynamicMtrlSettingTexParam[_ParamType] = _tex;
	}

	SetDefaultDynamicMtrlSetting();
}

bool CRenderComponent::HaveDynamicMtrlScalarParam(SCALAR_PARAM _ParamType)
{
	// 맵 Find
	auto iter = m_mapDynamicMtrlSettingScalarParam.find(_ParamType);

	if (iter == m_mapDynamicMtrlSettingScalarParam.end())
		return false; // 없음
	else
		return true; // 있음
}

bool CRenderComponent::HaveDynamicMtrlTexParam(TEX_PARAM _ParamType)
{
	// 맵 Find
	auto iter = m_mapDynamicMtrlSettingTexParam.find(_ParamType);

	if (iter == m_mapDynamicMtrlSettingTexParam.end())
		return false; // 없음
	else
		return true; // 있음
}

ScalarValueType CRenderComponent::GetDynamicMtrlSettingScalarParam(SCALAR_PARAM _ParamType)
{
	if (true == HaveDynamicMtrlScalarParam(_ParamType))
	{
		// 값이 있으면 해당 값 반환
		// std::get함수는 값을 받아오는 쪽에서 쓰세요!!!
		return m_mapDynamicMtrlSettingScalarParam[_ParamType];
	}
	else
	{   // 없다면 빈값인 monostate 반환
		return ScalarValueType();
	}
}

Ptr<CTexture> CRenderComponent::GetDynamicMtrlSettingTexParam(TEX_PARAM _ParamType)
{
	if (true == HaveDynamicMtrlTexParam(_ParamType))
	{
		// 값이 있으면 해당 값 반환
		return m_mapDynamicMtrlSettingTexParam[_ParamType];
	}
	else
	{
		// 없다면 nullptr 반환
		return nullptr;
	}
}
