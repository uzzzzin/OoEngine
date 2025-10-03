#pragma once
#include "CComponent.h"

#include "CMesh.h"
#include "CMaterial.h"

class CRenderComponent :
    public CComponent
{
private:
    Ptr<CMesh>      m_Mesh;
    //Ptr<CMaterial>  m_Material;

    Ptr<CMaterial>  m_CurMtrl;      // 현재 사용중인 Mtrl
    Ptr<CMaterial>  m_SharedMtrl;   // 공유된 Mtrl, AssetMgr가 알고 있는 Mtrl임
    Ptr<CMaterial>  m_DynamicMtrl;  // 원본 Mtrl의 사본Mtrl

protected:
	//using ScalarValueType = std::variant<int, float, Vec2, Vec4, Matrix>;
    map<SCALAR_PARAM, ScalarValueType> m_mapDynamicMtrlSettingScalarParam;
    map<TEX_PARAM, Ptr<CTexture> >     m_mapDynamicMtrlSettingTexParam;

public:
    void SetMesh(Ptr<CMesh> _Mesh) { m_Mesh = _Mesh; }
    void SetMaterial(Ptr<CMaterial> _Mtrl); // 세팅할 Mtrl은 Dynamic Mtrl이 아니라 AssetMgr가 알고 있는 Mtrl이어야 해요.

    Ptr<CMesh> GetMesh() { return m_Mesh; }
    Ptr<CMaterial> GetMaterial() { return m_CurMtrl; }
    //TODO 동적 재질은 레벨이 플레이 모드일 때만 사용가능하도록 함.
    //TODO 레벨이 플레이 되는 도중에 필요한 순간에 일시적으로 복제를 떠서 쓰는 것.
    //TODO 레벨이 플레이 상태가 아닐 때는, 동적 재질은 존재하지 않는 것.? 사용하지 않는 것.
    //TODO 그래서 AssetMgr에도 동적 재질을 등록하지 않는 거임.. 이 RenderComponent의 비밀스런 소유물 정도
    //TODO 플레이 상태가 아닐 때 SharedMtrl을 이용해 참조할 Mtrl이 이거다~ 라고 알려주는정도...의 용도?
    Ptr<CMaterial> GetDynamicMaterial();
    Ptr<CMaterial> GetSharedMaterial() { return m_SharedMtrl; }
    void RevertToSharedMaterial(); // Cur Mtrl : Dynamic -> Shared Mtrl

	//! Dynamic Mtrl Param Setting
    template<typename T>
    void SetDynamicMtrlScalarParam(SCALAR_PARAM _ParamType, const T& _value);
    void SetDynamicMtrlTexParam(TEX_PARAM _ParamType, Ptr<CTexture> _tex); //{ m_mapDynamicMtrlSettingTexParam.insert({ _ParamType, _tex }); }
	void SetDefaultDynamicMtrlSetting(); // 기본 DynamicMtrl 세팅을 머터리얼에 넘기는 함수

    // 맵 자체를 반환
	map<SCALAR_PARAM, ScalarValueType> GetMapDynamicMtrlSettingScalarParam() { return m_mapDynamicMtrlSettingScalarParam; }
	map<TEX_PARAM, Ptr<CTexture>> GetMapDynamicMtrlSettingTexParam() { return m_mapDynamicMtrlSettingTexParam; }

    // 값 하나를 반환
    ScalarValueType GetDynamicMtrlSettingScalarParam(SCALAR_PARAM _ParamType); // 없으면 monostate 반환
    Ptr<CTexture> GetDynamicMtrlSettingTexParam(TEX_PARAM _ParamType);

    // 각각 Map에 Type에 해당하는 값이 있는가? 있으면 true, 없으면 false
    bool HaveDynamicMtrlScalarParam(SCALAR_PARAM _ParamType);
    bool HaveDynamicMtrlTexParam(TEX_PARAM _ParamType);
    

public:
	virtual void begin() override; // 만약 자식 RenderComponent에서 오버라이딩한다면,, 꼭 해당(부모)함수를 실행해야 함.
    virtual void finaltick() {};
    virtual void UpdateData() = 0;
    virtual void render() = 0;

    virtual void SaveToFile(FILE* _File) override;
    virtual void LoadFromFile(FILE* _File) override;

public:
    CRenderComponent(COMPONENT_TYPE _Type);
    CRenderComponent(const CRenderComponent& _Other);
    ~CRenderComponent();
};

template<typename T>
void CRenderComponent::SetDynamicMtrlScalarParam(SCALAR_PARAM _ParamType, const T& _value)
{
    if (false == HaveDynamicMtrlScalarParam(_ParamType))
    {
        // 기존에 없었던 타입이 추가되면, 새로 맵에 삽입
	    m_mapDynamicMtrlSettingScalarParam.insert({ _ParamType, _value });
    }
    else
    {
        // 기존에 있던 타입이었다면, 해당 타입의 값을 변경
        //iter->second = _value;
        m_mapDynamicMtrlSettingScalarParam[_ParamType] = _value;
    }
}