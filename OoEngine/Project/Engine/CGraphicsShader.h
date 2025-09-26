#pragma once
#include "CShader.h"
class CGraphicsShader :
    public CShader
{
private:
    // ID3DBlob
    // GPU가 이해할 수 있도록 HLSL 코드(바이너리)를 컴파일하고,
    // 그 컴파일한 결과물인 쉐이더 코드를 보관하는 역할? 위치?
    ComPtr<ID3D11VertexShader>      m_VS;
    ComPtr<ID3DBlob>                m_VSBlob;

    ComPtr<ID3D11HullShader>        m_HS;
    ComPtr<ID3DBlob>                m_HSBlob;
    
    ComPtr<ID3D11DomainShader>      m_DS;
    ComPtr<ID3DBlob>                m_DSBlob;
    
    ComPtr<ID3D11GeometryShader>    m_GS;
    ComPtr<ID3DBlob>                m_GSBlob;
    
    ComPtr<ID3D11PixelShader>       m_PS;
    ComPtr<ID3DBlob>                m_PSBlob;

    ComPtr<ID3D11InputLayout>       m_Layout;
    D3D11_PRIMITIVE_TOPOLOGY        m_Topology;

    // Rasterizer State
    RS_TYPE                         m_RSType;

    // OutputMerge
    // DepthStencilState
    DS_TYPE                         m_DSType;

    // BlendState
    BS_TYPE                         m_BSType;

    // Shader Domain
    SHADER_DOMAIN                   m_Domain;

public:
    int CreateVertexShader(const wstring& _strFileName, const string& _strFuncName); // +Vertex Layout 생성도 여기서 진행
    int CreateHullShader(const wstring& _strFileName, const string& _strFuncName);
    int CreateDomainShader(const wstring& _strFileName, const string& _strFuncName);
    int CreateGeometryShader(const wstring& _strFileName, const string& _strFuncName);
    int CreatePixelShader(const wstring& _strFileName, const string& _strFuncName);

    void SetTopology(D3D11_PRIMITIVE_TOPOLOGY _Topology) { m_Topology = _Topology; }
    void SetRSType(RS_TYPE _Type) { m_RSType = _Type; }
    void SetDSType(DS_TYPE _Type) { m_DSType = _Type; }
    void SetBSType(BS_TYPE _Type) { m_BSType = _Type; }
    void SetDomain(SHADER_DOMAIN _domain) { m_Domain = _domain; }

    D3D11_PRIMITIVE_TOPOLOGY GetTopology() { return m_Topology; }
    SHADER_DOMAIN GetDomain() { return m_Domain; }

public:
    virtual int UpdateData();

public:
    virtual int Load(const wstring& _strFilePath) { CShader::Load(_strFilePath); return S_OK; }
    virtual int Save(const wstring& _strFilePath) { CShader::Save(_strFilePath); return S_OK; }

public:
    CGraphicsShader();
    ~CGraphicsShader();
};

