#pragma once
#include "CEntity.h"
#include "Ptr.h"

class CAsset :
    public CEntity
{
private:
    wstring             m_Key; 
    wstring             m_RelativePath; // 상대 경로
    int                 m_RefCount;     // 참조 카운트
    const ASSET_TYPE    m_Type;

    bool                m_bEngine; // 엔진에서 직접 생성시킨 애셋인지 아닌지
    // 엔진에서 직접 생성시킨 애셋 <> 파일로 로딩된 애셋
    // 엔진 애셋은 저장하는 게 무의미함

private:
    //! Asset은 AssetMgr를 통해서만 Load,Save 될 수 있도록 함. (private)
    //! Asset 클래스는 객체를 생성할 수 없도록 해야 함.
    //! 그래서 Save/Load 순수가상함수를 만듦.
    virtual int Load(const wstring& _strFilePath) = 0;
    virtual int Save(const wstring& _strFilePath) = 0;

protected:
    void SetRelativePath(const wstring& _strPath) { m_RelativePath = _strPath; }

public:
    const wstring& GetKey() { return m_Key; }
    const wstring& GetRelativePath() { return m_RelativePath; }
    ASSET_TYPE GetType() { return m_Type; }
    bool IsEngineAsset() { return m_bEngine; }

private:
    void SetKey(const wstring& _Key) { m_Key = _Key; }
    
    int GetRefCount() { return m_RefCount; }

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
    virtual CAsset* Clone() = 0;

    // 기본생성자 제거
    CAsset(ASSET_TYPE _Type, bool _bEngine);
    CAsset(const CAsset& _Origin);
    ~CAsset();

    friend class CAssetMgr;

    // Ptr 클래스로부터 파생된 T 클래스들은 다 friend 선언하겠다는 뜻.
    template<typename T>
    friend class Ptr;
};

