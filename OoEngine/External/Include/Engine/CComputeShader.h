#pragma once
#include "CShader.h"
class CComputeShader :
    public CShader
{
private:
    ComPtr<ID3D11ComputeShader>      m_CS;
    ComPtr<ID3DBlob>                 m_CSBlob;

protected:
    tMaterialConstBuffer            m_ConstBuffer;

    // 쓰레드를 가질 그룹의 개수 x,y,z
    UINT                            m_GroupX;
    UINT                            m_GroupY;
    UINT                            m_GroupZ;

    // 그룹 하나의 쓰레드 개수 x,y,z
    UINT                            m_ThreadsPerGroupX;
    UINT                            m_ThreadsPerGroupY;
    UINT                            m_ThreadsPerGroupZ;

public:
    int CreateComputeShader(const wstring& _strFileName, const string& _strFuncName);

public:
    virtual int UpdateData() = 0;
    virtual void Clear() = 0;
    virtual void CalculateGroupCount() = 0; // 그룹의 개수를 구하는(계산하는) 함수

public:
    int Execute();

public:
    virtual int Load(const wstring& _strFilePath) { CShader::Load(_strFilePath); return S_OK; }
    virtual int Save(const wstring& _strFilePath) { CShader::Save(_strFilePath); return S_OK; }

public:
    // 상속받은 클래스의 생성자 초기화 시 값 결정
    CComputeShader(UINT _ThreadPerGroupX, UINT _ThreadPerGroupY, UINT _ThreadPerGroupZ );
    ~CComputeShader();
};

