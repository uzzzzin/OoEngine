#pragma once
#include "singleton.h"

#include "CAsset.h"
#include "CPathMgr.h"

#include "CTexture.h"
#include "CMesh.h"
#include "CGraphicsShader.h"
#include "CMaterial.h"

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
    void AddAsset(const wstring& _strKey, T* _Asset);

    template<typename T>
    Ptr<T> FindAsset(const wstring& _strKey);

    template<typename T>
    Ptr<T> Load(const wstring& _strKey, const wstring& _strRelativePath);
};

// ========================================================================
template<typename T>
ASSET_TYPE GetAssetType()
{
    const type_info& info = typeid(T); // 템플릿에서도 어떤 타입인지 알 수 있게 해줌
    ASSET_TYPE Type = ASSET_TYPE::END;

    if (&info == &typeid(CMesh))
        Type = ASSET_TYPE::MESH;
    else if (&info == &typeid(CGraphicsShader))
        Type = ASSET_TYPE::GRAPHICS_SHADER;
    else if (&info == &typeid(CTexture))
        Type = ASSET_TYPE::TEXTURE;
    else if (&info == &typeid(CMaterial))
        Type = ASSET_TYPE::MATERIAL;

    return Type;
}

// ========================================================================
template<typename T>
inline void CAssetMgr::AddAsset(const wstring& _strKey, T* _Asset)
{
    ASSET_TYPE Type = GetAssetType<T>();

    // Key가 중복이면 터짐.
    map<wstring, Ptr<CAsset>>::iterator iter = m_mapAssets[(UINT)Type].find(_strKey);
    assert(iter == m_mapAssets[(UINT)Type].end());

    m_mapAssets[(UINT)Type].insert(make_pair(_strKey, _Asset));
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

    return (T*)iter->second.Get();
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
