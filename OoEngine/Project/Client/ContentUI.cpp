#include "pch.h"
#include "ContentUI.h"

#include <Engine/CAssetMgr.h>
#include <Engine/CPathMgr.h>

#include "TreeUI.h"
#include "Inspector.h"


ContentUI::ContentUI()
	: EditorUI("Content", "##Content")
{
	// 자식 TreeUI 생성
	m_Tree = new TreeUI("ContentTree");
	m_Tree->SetShowRoot(false);
	m_Tree->SetShowFileName(true);
	AddChildUI(m_Tree);

	// 항목 선택했을 떄 동작할 Delegate 등록
	m_Tree->RegisterSelectDelegate(this, (UI_DELEGATE_PARAM1)&ContentUI::SelectAsset);

	// ContentUI Drag 기능 ON
	m_Tree->SetUseDrag(true);

	// 컨텐츠 폴더로 부터 컨텐츠 로딩
	ReloadContent();

	// TreeUI에 들어갈 Asset Contents 채우기
	UpdateContent();

	// Shader들의 ShaderData 로드
	const map<wstring, Ptr<CAsset>>& pGShaders = CAssetMgr::GetInst()->GetAssets(ASSET_TYPE::GRAPHICS_SHADER);
	const map<wstring, Ptr<CAsset>>& pCShaders = CAssetMgr::GetInst()->GetAssets(ASSET_TYPE::COMPUTE_SHADER);

	for (const auto& pair : pGShaders)
	{
		wstring path = CPathMgr::GetContentPath();
		path += L"shaderData\\" + pair.second->GetKey();
		path += L".shaderdata";
		pair.second->Load(path);
	}

	for (const auto& pair : pCShaders)
	{
		wstring path = CPathMgr::GetContentPath();
		path += L"shaderData\\" + pair.second->GetKey();
		path += L".shaderdata";
		pair.second->Load(path);
	}
}

ContentUI::~ContentUI()
{
}

void ContentUI::render_tick()
{
	if (true == CAssetMgr::GetInst()->IsAssetChanged())
	{
		UpdateContent();
	}
}

void ContentUI::UpdateContent()
{
	// Tree 내용을 삭제
	m_Tree->Clear();

	// Dummy용 RootNode 추가
	TreeNode* pRootNode = m_Tree->AddTreeNode(nullptr, "DummyRoot");
	m_Tree->SetShowRoot(false);

	// AssetMgr로 부터 Asset 정보를 받아와 트리에 반영시킴.
	for (UINT i = 0; i < (UINT)ASSET_TYPE::END; ++i)
	{
		// 1. Asset Type 별로, 카테고리처럼 보일 노드를 만든다.
		TreeNode* pCategoryNode = m_Tree->AddTreeNode(pRootNode, ASSET_TYPE_STRING[i]);
		pCategoryNode->SetFrameFlag(true);

		// 2. 해당 카테고리에 들어갈 애셋들을 불러와 넣어준다.
		const map<wstring, Ptr<CAsset>>& mapAsset = CAssetMgr::GetInst()->GetAssets((ASSET_TYPE)i);
		for (const auto& pair : mapAsset)
		{
			m_Tree->AddTreeNode(pCategoryNode, ToString(pair.first).c_str(), (DWORD_PTR)pair.second.Get());
		}
	}
}

void ContentUI::ReloadContent()
{
	// Content 폴더 하위에 존재하는 모든 파일명을 알아낸다.
	FindFileName(CPathMgr::GetContentPath());

	// 찾은 파일 상대 경로를 이용해 애셋 로드
	for (size_t i = 0; i < m_vecContentName.size(); ++i)
	{
		ASSET_TYPE type = GetAssetTypeFromExt(m_vecContentName[i]);

		switch (type)
		{
			case ASSET_TYPE::PREFAB:
				CAssetMgr::GetInst()->Load<CPrefab>(m_vecContentName[i], m_vecContentName[i]);
				break;
			case ASSET_TYPE::FSM:
				CAssetMgr::GetInst()->Load<CFSM>(m_vecContentName[i], m_vecContentName[i]);
				break;
			case ASSET_TYPE::MESH:
				CAssetMgr::GetInst()->Load<CMesh>(m_vecContentName[i], m_vecContentName[i]);
				break;
			//case ASSET_TYPE::MESH_DATA:
				//CAssetMgr::GetInst()->Load<CMeshData>(m_vecContentName[i], m_vecContentName[i]);
				//break;
			case ASSET_TYPE::MATERIAL:
				CAssetMgr::GetInst()->Load<CMaterial>(m_vecContentName[i], m_vecContentName[i]);
				break;
			case ASSET_TYPE::TEXTURE:
				CAssetMgr::GetInst()->Load<CTexture>(m_vecContentName[i], m_vecContentName[i]);
				break;
			case ASSET_TYPE::SOUND:
				CAssetMgr::GetInst()->Load<CSound>(m_vecContentName[i], m_vecContentName[i]);
				break;
			case ASSET_TYPE::END:
				continue;

			case ASSET_TYPE::GRAPHICS_SHADER:
			{
				path shaderDataPath = m_vecContentName[i];
				wstring key = shaderDataPath.stem().wstring(); // Asset Key엔 확장자와 폴더를 제외한 이름만 사용
				wstring relativePath = m_vecContentName[i]; // 실제 파일을 찾을 때는 기존 상대경로 그대로 사용

				CAssetMgr::GetInst()->Load<CGraphicsShader>(key, relativePath);
			}
				break;
		}
	}
	// Content 폴더 내에 있는 에셋의 상대경로정보를 다시 삭제한다.
	m_vecContentName.clear();


	// Content 폴더에서 Reload를 통해 로딩한 실존 Asset들과, AssetMgr에서 참조하며 관리하고 있는 (기존)Asset들을 비교해
	// Asset의 실제 존재 여부를 판단한다.
	// (Content 폴더에서 Asset이 삭제되면 AssetMgr에서도 반영해주기 위함.)

	wstring strContentPath = CPathMgr::GetContentPath();

	for (UINT i = 0; i < (UINT)ASSET_TYPE::END; ++i)
	{
		if ((UINT)ASSET_TYPE::GRAPHICS_SHADER == i ||
			(UINT)ASSET_TYPE::COMPUTE_SHADER == i)
		{
			continue; // 실존 여부 판단 제외
		}

		const map<wstring, Ptr<CAsset>>& mapAssets = CAssetMgr::GetInst()->GetAssets((ASSET_TYPE)i);
		
		for (const auto& pair : mapAssets)
		{
			// 엔진 제작 애셋이었다면, 실존 여부 판단 제외
			if (true == pair.second->IsEngineAsset())
				continue;

			wstring fullPath = strContentPath + pair.second->GetRelativePath();
			// AssetMgr이 관리하는 Asset인데.. 실제로 Content폴더에 존재하지 않는다면? AssetMgr 참조 해제 후 삭제
			if(false == exists(fullPath))
			{
				GamePlayStatic::DeleteAsset(pair.second);
			}
		}
	}
}

UINT ContentUI::SelectAsset(DWORD_PTR _Data)
{
	// 인자로 들어온 노드의 Data는 애셋임.
	TreeNode* pSelectedNode = (TreeNode*)_Data;
	Ptr<CAsset> pSelectedAsset = (CAsset*)pSelectedNode->GetData();
	
	// 선택된 애셋을 인스펙터의 현재 타겟 애셋으로 등록
	Inspector* pInspector = CImGuiMgr::GetInst()->FindEditorUI<Inspector>("Inspector");
	pInspector->SetTargetAsset(pSelectedAsset);

	return 0;
}

void ContentUI::FindFileName(const wstring& _strFolderPath)
{
	WIN32_FIND_DATA FindData = {};

	wstring strFindPath = _strFolderPath + L"*.*";
 
	// 파일을 탐색하는 탐색 핸들 생성
	HANDLE hFindHnd = FindFirstFile(strFindPath.c_str(), &FindData);

	if (hFindHnd == INVALID_HANDLE_VALUE)
	{
		MessageBox(nullptr, strFindPath.c_str(), L"파일 탐색 실패", MB_OK); 
	}

	// 해당 폴더에 더 이상 파일 및 폴더가 존재하지 않을 때 까지 탐색 진행
	while (FindNextFile(hFindHnd, &FindData))
	{
		// 폴더였을 경우
		if (FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			if (!wcscmp(FindData.cFileName, L"..")) // 상위 폴더로 갈 수 없도록 continue
				continue;

			// 재귀로 해당 폴더를 탐색
			FindFileName(_strFolderPath + FindData.cFileName + L"\\");
		}
		else // 폴더가 아니라 파일일 경우
		{
			// 디렉터리까지 붙여서 최종 경로를 만들고, 상대 경로만 추출
			wstring RelativePath = CPathMgr::GetRelativePath(_strFolderPath + FindData.cFileName);
			m_vecContentName.push_back(RelativePath);
		}
	}

	FindClose(hFindHnd);
}

ASSET_TYPE ContentUI::GetAssetTypeFromExt(const path& _AssetName)
{
	path ext = _AssetName.extension();

	if (ext == L".pref" || ext == L".PREF")
	{
		return ASSET_TYPE::PREFAB;
	}

	else if (ext == L".png" || ext == L".PNG"
		|| ext == L".jpg" || ext == L".JPG"
		|| ext == L".jpeg" || ext == L".JPEG"
		|| ext == L".bmp" || ext == L".BMP"
		|| ext == L".tga" || ext == L".TGA"
		|| ext == L".dds" || ext == L".DDS")
	{
		return ASSET_TYPE::TEXTURE;
	}

	else if (ext == L".mesh" || ext == L".MESH")
	{
		return ASSET_TYPE::MESH;
	}

	//else if (ext == L".mdat" || ext == L".MDAT")
	//{
	//	return ASSET_TYPE::MESH_DATA;
	//}

	else if (ext == L".mp3" || ext == L".MP3"
		|| ext == L".wav" || ext == L".WAV"
		|| ext == L".ogg" || ext == L".OGG")
	{
		return ASSET_TYPE::SOUND;
	}

	else if (ext == L".mtrl" || ext == L".MTRL")
	{
		return ASSET_TYPE::MATERIAL;
	}

	else if (ext == L".fsm" || ext == L".FSM")
	{
		return ASSET_TYPE::FSM;
	}

	else if (ext == L".shaderdata" || ext == L".SHADERDATA")
	{
		return ASSET_TYPE::GRAPHICS_SHADER;
	}

	return ASSET_TYPE::END;
}
