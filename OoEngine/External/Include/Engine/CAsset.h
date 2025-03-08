#pragma once
#include "CEntity.h"
#include "Ptr.h"

class CAsset :
    public CEntity
{
private:
    wstring             m_Key;
    wstring             m_RelativePath;
    int                 m_RefCount;     // 참조 카운트
    const ASSET_TYPE    m_Type;

public:

    virtual int Load(const wstring& _strFilePath) { return E_FAIL; }

    const wstring& GetKey() { return m_Key; }
    const wstring& GetRelativePath() { return m_RelativePath; }

private:
    void SetKey(const wstring& _Key) { m_Key = _Key; }
    void SetRelativePath(const wstring& _RelativePath) { m_RelativePath = _RelativePath; }
    
    int GetRefCount() { return m_RefCount; }
    ASSET_TYPE GetType() { return m_Type; }

    void AddRef() { ++m_RefCount; }
    //void SubRef() { --m_RefCount; }
    void Release()
    {
        --m_RefCount;
        if (0 >= m_RefCount)
        {
            delete this;
        }
    }

public:
    // 기본생성자 제거
    CAsset(ASSET_TYPE _Type);
    CAsset(const CAsset& _Origin) = delete; // 애셋은 복사생성 시킬 일이 없을 것 같아서 삭제.
    ~CAsset();

    friend class CAssetMgr;

    // Ptr 클래스로부터 파생된 T 클래스들은 다 friend 선언하겠다는 뜻.
    template<typename T>
    friend class Ptr;
};

