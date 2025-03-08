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

public:
    void init();

private:
    void CreateDefaultMesh();
    void CreateDefaultGraphicsShader();
    void CreateDefaultMaterial();


public:
    template<typename T>
    void AddAsset(const wstring& _strKey, Ptr<T> _Asset);

    template<typename T>
    Ptr<T> FindAsset(const wstring& _strKey);

    template<typename T>
    Ptr<T> Load(const wstring& _strKey, const wstring& _strRelativePath);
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
    else if constexpr (sameCheck<T, CTexture>)
        return ASSET_TYPE::TEXTURE;
    else if constexpr (sameCheck<T, CMaterial>)
        return ASSET_TYPE::MATERIAL;
    else
        return ASSET_TYPE::END;
}

// ========================================================================
template<typename T>
inline void CAssetMgr::AddAsset(const wstring& _strKey, Ptr<T> _Asset)
{
    //ASSET_TYPE Type = GetAssetType<T>();

    //// Key가 중복이면 터짐.
    //map<wstring, Ptr<CAsset>>::iterator iter = m_mapAssets[(UINT)Type].find(_strKey);
    //assert(iter == m_mapAssets[(UINT)Type].end());

    //m_mapAssets[(UINT)Type].insert(make_pair(_strKey, _Asset));


    Ptr<T> FoundAsset = FindAsset<T>(_strKey);

    assert(FoundAsset.Get() == nullptr); // 찾지 못했거나 잘못된 타입의 애셋이라면 assert

    ASSET_TYPE type = GetAssetType<T>();

    m_mapAssets[(UINT)type].insert(make_pair(_strKey, _Asset.Get()));
    _Asset->m_Key = _strKey;
}

// =======================================================================
template<typename T>
Ptr<T> CAssetMgr::FindAsset(const wstring& _strKey)
{
    ASSET_TYPE Type = GetAssetType<T>();

    map<wstring, Ptr<CAsset>>::iterator iter = m_mapAssets[(UINT)Type].find(_strKey);

    if (iter == m_mapAssets[(UINT)Type].end())
    {
        return nullptr;
    }

#ifdef _DEBUG
    return dynamic_cast<T*>(iter->second.Get());
#else
    return (T*)iter->second.Get();
#endif
}

template<typename T>
Ptr<T> CAssetMgr::Load(const wstring& _strKey, const wstring& _strRelativePath)
{
    Ptr<T> pAsset = FindAsset<T>(_strKey);

    // 로딩할 때 사용할 키로 이미 다른 에셋이 있다면
    if (nullptr != pAsset)
    {
        return (T*)pAsset.Get();
    }

    wstring strFilePath = CPathMgr::GetContentPath();
    strFilePath += _strRelativePath;

    pAsset = new T;
    if (FAILED(pAsset->Load(strFilePath)))
    {
        MessageBox(nullptr, L"Failed to load the Asset !! ", L"Failed to load the Asset !!", MB_OK);
        pAsset = nullptr;
        return nullptr;
    }

    pAsset->SetKey(_strKey);
    pAsset->SetRelativePath(_strRelativePath);
    AddAsset<T>(_strKey, (T*)pAsset.Get());

    return (T*)pAsset.Get();
}
