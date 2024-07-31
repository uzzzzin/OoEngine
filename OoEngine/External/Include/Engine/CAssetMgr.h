#pragma once
#include "singleton.h"

#include "CAsset.h"

#include "CMesh.h"
#include "CGraphicsShader.h"

//class CMesh;
//class CGraphicsShader;

class CAssetMgr :
    public CSingleton<CAssetMgr>
{
    SINGLETON(CAssetMgr)

private:
    map<wstring, CAsset*>   m_mapAssets[(UINT)ASSET_TYPE::END];

public:
    void init();

public:
    template<typename T>
    void AddAsset(const wstring& _strKey, T* _Asset);

    template<typename T>
    T* FindAsset(const wstring& _strKey);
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

    return Type;
}

// ========================================================================
template<typename T>
inline void CAssetMgr::AddAsset(const wstring& _strKey, T* _Asset)
{
    ASSET_TYPE Type = GetAssetType<T>();

    // Key가 중복이면 터짐.
    map<wstring, CAsset*>::iterator iter = m_mapAssets[(UINT)Type].find(_strKey);
    assert(iter == m_mapAssets[(UINT)Type].end());

    m_mapAssets[(UINT)Type].insert(make_pair(_strKey, _Asset));
}

// =======================================================================
template<typename T>
inline T* CAssetMgr::FindAsset(const wstring& _strKey)
{
    ASSET_TYPE Type = GetAssetType<T>();

    map<wstring, CAsset*>::iterator iter = m_mapAssets[(UINT)Type].find(_strKey);

    if (iter == m_mapAssets[(UINT)Type].end())
    {
        return nullptr;
    }

    return (T*)iter->second;
}