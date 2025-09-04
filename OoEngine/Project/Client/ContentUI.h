#pragma once
#include "EditorUI.h"

class TreeUI;

class ContentUI :
    public EditorUI
{
private:
    TreeUI*         m_Tree;
    vector<wstring>  m_vecContentName; // 컨텐츠 폴더에 있는 애셋들의 상대경로

public:
    void UpdateContent(); // 컨텐츠들을 지속적으로 갱신시켜줄 함수 (이미 등록된 것들을 Tree에 갱신)
    void ReloadContent(); // 컨텐츠 폴더에 있는 애셋들을 메모리에다 로딩하는 함수

private:
    UINT SelectAsset(DWORD_PTR _Data); // 델리게이트 등록된 함수
    void FindFileName(const wstring& _strFolderPath);
    ASSET_TYPE GetAssetTypeFromExt(const path& _AssetName); // 상대경로에 든 파일 확장자를 통해 ASSET_TYPE을 구별하는 함수

public:
    virtual void render_tick() override;

public:
    ContentUI();
    ~ContentUI();
};

