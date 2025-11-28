#pragma once
#include "CAsset.h"
class CTexture :
    public CAsset
{
private:
    ScratchImage                        m_Image;    // 텍스쳐 로딩 및 시스템 메모리 관리
    ComPtr<ID3D11Texture2D>             m_Tex2D;    // 텍스쳐 데이터를 GPU 메모리에 관리
    D3D11_TEXTURE2D_DESC                m_Desc;     // 텍스쳐 생성 정보

    ComPtr<ID3D11RenderTargetView>      m_RTV;      // 렌더타겟 용도
    ComPtr<ID3D11DepthStencilView>      m_DSV;      // 뎊스 스텐실 용도
    ComPtr<ID3D11ShaderResourceView>    m_SRV;      // 텍스처로서 리소스 용도로 사용할 것이다 하는 뷰, 쉐이더에서 사용하는 용도(텍스쳐 레지스터(t) 바인딩)
    ComPtr<ID3D11UnorderedAccessView>   m_UAV;      // GPGPU(General Purpose GPU) - ComputeShader, 읽기 쓰기 동시가능, (Unordered Register(u) 에 바인딩 가능)

public:
    UINT GetWidth() { return m_Desc.Width; }
    UINT GetHeight() { return m_Desc.Height; }

    const Image* GetImage() const { return m_Image.GetImage(0, 0, 0); }
    ComPtr<ID3D11Texture2D> GetTex2D() { return m_Tex2D; }
    D3D11_TEXTURE2D_DESC GetDesc() { return m_Desc; }
    ComPtr<ID3D11RenderTargetView>    GetRTV() { return m_RTV; }
    ComPtr<ID3D11DepthStencilView>    GetDSV() { return m_DSV; }
    ComPtr<ID3D11ShaderResourceView>  GetSRV() { return m_SRV; }
    ComPtr<ID3D11UnorderedAccessView> GetUAV() { return m_UAV; }

    tPixel* GetPixels(); // CPU에서 텍스쳐의 픽셀 데이터를 가져오는 함수

    // _BindFlag(D3D11_BIND_FLAG)
    int Create(UINT _Width, UINT _Height
        , DXGI_FORMAT _Format, UINT _BindFlag, D3D11_USAGE _Usage = D3D11_USAGE_DEFAULT);

    int Create(ComPtr<ID3D11Texture2D> _Texture2D);

    // vecTex안에 아틀라스를 만들 텍스쳐를 담아야 함.
    // unitSize는 한 칸의 사이즈
    // Width, Height는 아틀라스 텍스쳐의 크기
    int CreateAtlas(vector<Ptr<CTexture>> _vecTex, Vec2 _unitSize, UINT _Width, UINT _Height, 
                    DXGI_FORMAT _Format, UINT _BindFlag, D3D11_USAGE _Usage = D3D11_USAGE_DEFAULT);

private:
    virtual int Load(const wstring& _strFilePath) override;
    virtual int Save(const wstring& _strFilePath) { return E_FAIL; }

public:
    int SaveToFile(const wstring& _strFileName);  // 컨텐츠 경로 기준의 파일 이름 (texture\\dddd.png)

public:
    void UpdateData(int _RegisterNum);
    void UpdateData_CS_SRV(int _RegisterNum);
    void UpdateData_CS_UAV(int _RegisterNum);

    static void Clear(int _RegisterNum);
    static void Clear_CS_SRV(int _RegisterNum);
    static void Clear_CS_UAV(int _RegisterNum);

    CLONE_DISABLE(CTexture)
public:
    CTexture(bool _bEngine = false);
    ~CTexture();

    friend class CAssetMgr;
};

