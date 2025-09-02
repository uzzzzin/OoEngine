#pragma once
#include "CAsset.h"

#include "CGraphicsShader.h"
#include "CTexture.h"

// Material은 텍스처, 색상, 반사율, 투명도, 셰이더 설정 등과 같은 시각적인 특성을 포함.
// 오브젝트가 화면에 어떻게 나타날지를 결정하는 요소.
class CMaterial :
    public CAsset
{
public:
    tMaterialConstBuffer    m_MtrlConst;
	Ptr<CTexture>           m_arrTex[(UINT)TEX_PARAM::END]; // 배열 인덱스 == 텍스쳐 Register num
	Ptr<CGraphicsShader>    m_Shader;

	bool					m_bDynamic; // this가 Dynamic Mtrl(사본)인지 알 수 있는 값

public:
    void SetShader(Ptr<CGraphicsShader> _Shader) { m_Shader = _Shader; }
    void SetTexParam(TEX_PARAM _Param, Ptr<CTexture> _pTex) { m_arrTex[_Param] = _pTex; }
    template<typename T>
    void SetScalarParam(SCALAR_PARAM _ParamType, const T& _Value);

	Ptr<CGraphicsShader> GetShader() { return m_Shader; }
	bool IsDynamic() { return m_bDynamic; }
	Ptr<CMaterial> GetDynamicMtrl();

	void* GetScalarParam(SCALAR_PARAM _Param);
	Ptr<CTexture>& GetTexParam(TEX_PARAM _TexParam) { return m_arrTex[_TexParam]; }

    void UpdateData();

private:
	virtual int Load(const wstring& _strFilePath) { return E_FAIL; }
	virtual int Save(const wstring& _strFilePath) { return E_FAIL; }

public:
	CLONE(CMaterial)
    CMaterial();
    ~CMaterial();
};

template<typename T>
void CMaterial::SetScalarParam(SCALAR_PARAM _ParamType, const T& _Value)
{
	const T* pValue = &_Value;

	switch (_ParamType)
	{
	case INT_0:
	case INT_1:
	case INT_2:
	case INT_3:
		m_MtrlConst.iArr[_ParamType] = *((int*)pValue);
		break;

	case FLOAT_0:
	case FLOAT_1:
	case FLOAT_2:
	case FLOAT_3:
		m_MtrlConst.fArr[_ParamType - FLOAT_0] = *((float*)pValue);
		break;

	case VEC2_0:
	case VEC2_1:
	case VEC2_2:
	case VEC2_3:
		m_MtrlConst.v2Arr[_ParamType - VEC2_0] = *((Vec2*)pValue);
		break;
	case VEC4_0:
	case VEC4_1:
	case VEC4_2:
	case VEC4_3:
		m_MtrlConst.v4Arr[_ParamType - VEC4_0] = *((Vec4*)pValue);
		break;
	case MAT_0:
	case MAT_1:
	case MAT_2:
	case MAT_3:
		m_MtrlConst.matArr[_ParamType - MAT_0] = *((Matrix*)pValue);
		break;
	}
}