#pragma once
#include "singleton.h"

#include "CAsset.h"
#include "CPathMgr.h"
#include "assets.h"

class CAssetMgr :
    public CSingleton<CAssetMgr>
{
    SINGLETON(CAssetMgr)

private:
    map<wstring, Ptr<CAsset>>   m_mapAssets[(UINT)ASSET_TYPE::END];
    bool                        m_AssetChanged; // 애셋이 사라지거나 추가되거나 등 변경 사항을 감지

public:
    void init();
    void tick() { m_AssetChanged = false; }

private:
    void CreateDefaultMesh();
    void CreateDefaultGraphicsShader();
    void CreateDefaultComputeShader();
    void CreateDefaultMaterial();

private:
    void ReleaseAsset(ASSET_TYPE _type, const wstring& _strKey);

public:
    template<typename T>
    void AddAsset(const wstring& _strKey, Ptr<T> _Asset);

    template<typename T>
    Ptr<T> FindAsset(const wstring& _strKey);

    template<typename T>
    Ptr<T> Load(const wstring& _strKey, const wstring& _strRelativePath);

    bool IsAssetChanged() { return m_AssetChanged; }
    void GetAssetNames(ASSET_TYPE _Type, vector<string>& _vec);
    const map<wstring, Ptr<CAsset>>& GetAssets(ASSET_TYPE _Type) { return m_mapAssets[(UINT)_Type]; }

    // _BindFlag(D3D11_BIND_FLAG)
    Ptr<CTexture> CreateTexture(const wstring& _strKey, UINT _Width, UINT _Height, 
        DXGI_FORMAT _Format, UINT _BindFlag, D3D11_USAGE _Usage = D3D11_USAGE_DEFAULT);

    Ptr<CTexture> CreateTexture(const wstring& _strKey, ComPtr<ID3D11Texture2D> _Texture2D);

    Ptr<CTexture> CreateAtlasTexture(const wstring& _strKey, vector<Ptr<CTexture>> _vecTex, Vec2 _unitSize, UINT _Width, UINT _Height,
        DXGI_FORMAT _Format, UINT _BindFlag, D3D11_USAGE _Usage = D3D11_USAGE_DEFAULT);

    friend class CTaskMgr;
};

// ========================================================================

template<typename T1, typename T2>
constexpr bool sameCheck = false;

template<typename T1>
constexpr bool sameCheck<T1, T1> = true; // type이 같으면 true 예요.

// ========================================================================
template<typename T>
ASSET_TYPE GetAssetType() // T 타입과 두번째 인자의 타입이 같다면 true 예요. 
{
    if constexpr (sameCheck<T, CMesh>)
        return ASSET_TYPE::MESH;
    else if constexpr (sameCheck<T, CGraphicsShader>)
        return ASSET_TYPE::GRAPHICS_SHADER;    
    else if constexpr (sameCheck<T, CComputeShader>)
        return ASSET_TYPE::COMPUTE_SHADER;
    else if constexpr (sameCheck<T, CTexture>)
        return ASSET_TYPE::TEXTURE;
    else if constexpr (sameCheck<T, CMaterial>)
        return ASSET_TYPE::MATERIAL;
    else if constexpr (sameCheck<T, CPrefab>)
        return ASSET_TYPE::PREFAB;    
    else if constexpr (sameCheck<T, CSound>)
        return ASSET_TYPE::SOUND;    
    else if constexpr (sameCheck<T, CFSM>)
        return ASSET_TYPE::FSM;
    else
        return ASSET_TYPE::END;
}

// ========================================================================
template<typename T>
inline void CAssetMgr::AddAsset(const wstring& _strKey, Ptr<T> _Asset)
{
    Ptr<T> FoundAsset = FindAsset<T>(_strKey);

    assert(FoundAsset.Get() == nullptr); // 찾지 못했거나 잘못된 타입의 애셋이라면 assert

    ASSET_TYPE type = GetAssetType<T>();

    m_mapAssets[(UINT)type].insert(make_pair(_strKey, _Asset.Get()));
    _Asset->m_Key = _strKey;

    // Shader들은 ShaderData 상대경로 지정.
    if constexpr (std::is_same_v<CGraphicsShader, T>)
    {
        dynamic_cast<CGraphicsShader*>(_Asset.Get())->SetRelativeShaderDataPath();
    }

    if constexpr (std::is_same_v<CComputeShader, T>)
    {
        dynamic_cast<CComputeShader*>(_Asset.Get())->SetRelativeShaderDataPath();
    }

    m_AssetChanged = true;
}

// =======================================================================
template<typename T>
inline Ptr<T> CAssetMgr::FindAsset(const wstring& _strKey)
{
    ASSET_TYPE Type = GetAssetType<T>();

    map<wstring, Ptr<CAsset>>::iterator iter = m_mapAssets[(UINT)Type].find(_strKey);

    if (iter == m_mapAssets[(UINT)Type].end())
    {
        return nullptr;
    }

    //return Ptr<T>((T*)iter->second.Get());

#ifdef _DEBUG
    T* tempAsset = dynamic_cast<T*>(iter->second.Get()); // 안전한 변환
#else
    T* tempAsset = static_cast<T*>(iter->second.Get());  // 성능 최적화
#endif
    return Ptr<T>(tempAsset); // Ptr<T>로 래핑하여 반환
}

template<typename T>
Ptr<T> CAssetMgr::Load(const wstring& _strKey, const wstring& _strRelativePath)
{
    Ptr<CAsset> pAsset = FindAsset<T>(_strKey).Get(); // 부모 클래스와 호환시키기 위해 .Get()으로 받음.

    // 로딩할 때 사용할 키로 이미 다른 에셋이 있다면
    if (nullptr != pAsset.Get())
    {
        return (T*)pAsset.Get();
    }

    wstring strFilePath = CPathMgr::GetContentPath();
    strFilePath += _strRelativePath;

    if constexpr (std::is_same_v<CComputeShader, T>) //|| std::is_same_v<CGraphicsShader, T>)
    {
        return nullptr;
    }
    else
    {
        if constexpr (std::is_same_v<CFSM, T>)
            pAsset = new CFSM(nullptr);
        else
            pAsset = new T;

        pAsset->SetKey(_strKey);
        pAsset->SetRelativePath(_strRelativePath);

        if (FAILED(pAsset->Load(strFilePath))) // 각 Asset들의 Load함수는 private 선언되어있음.
        {
            MessageBox(nullptr, strFilePath.c_str(), L"Failed to load the Asset !!", MB_OK);
            pAsset = nullptr;
            return nullptr;
        }

        AddAsset<T>(_strKey, (T*)pAsset.Get());

        m_AssetChanged = true;

        return (T*)pAsset.Get();
    }
}
