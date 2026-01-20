#include "pch.h"
#include "Anim2DAtlasBrowser.h"

Anim2DAtlasBrowser::Anim2DAtlasBrowser()
	: Anim2DEditorPanel("AtlasBrowser", "##Anim2DAtalsBrowser")
	, m_DefaultScale(300.f)
	, m_ZoomScale(1.f)
	, GridX(0)
	, GridY(0)
{
	bWarnArr.push_back(false);
	WarnMsgArr.push_back(u8"0은 유효한 값이 아님.");
}

Anim2DAtlasBrowser::~Anim2DAtlasBrowser()
{
}

void Anim2DAtlasBrowser::render_tick()
{
	//assert(nullptr != GetTarget());
	//! Test
	//ImGui::Text(ToString(GetTarget()->GetOwner()->GetName()).c_str());
	
	// ======================================================================================
	//! 1. Grid Setup
	//- 아틀라스 텍스쳐 고르기
	//- 아틀라스 텍스쳐 보기
	//- 아틀라스 그리드 가로 세로 값 설정하기
	//- 그리드 생성
	
	//! 2. Anim Select
	//- 각 셀들을 클릭할 수 있어야 함
	//- 클릭된 셀은 색칠
	// ======================================================================================

	//! 1-1. 아틀라스 텍스쳐 고르기
	// Atlas Texture가 선택되지 않았다면 파일탐색기 열어서 Atlas Texture 선택
	if (nullptr == m_SelectedAtlasTex)
	{
		if (ImGui::Button(u8"Atlas Texture 선택", ImVec2(200, 24)))
		{
			GetAtlasTexFromFileDialog();
		}
		return;
	}

	//! 1-2. 아틀라스 텍스쳐 보기
	// 원본 아틀라스 텍스쳐 사이즈
	float tex_width = m_SelectedAtlasTex->GetWidth();
	float tex_height = m_SelectedAtlasTex->GetHeight();

	float ratio = tex_height / tex_width;

	// UI에 보여질 텍스쳐 사이즈
	m_AtlasRenderWidth = m_DefaultScale * m_ZoomScale; // 휠 배율 적용
	m_AtlasRenderHeight = m_AtlasRenderWidth * ratio;

	ImGui::Image(m_SelectedAtlasTex->GetSRV().Get(), ImVec2(m_AtlasRenderWidth, m_AtlasRenderHeight), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f));

	// GetItemRectMin() 함수는 가장 최근에 추가된 ImGui 아이템의 좌상단 좌표를 반환하는 함수.
	// GetItemRectMax() 함수는 가장 최근에 추가된 ImGui 아이템의 우하단 좌표를 반환하는 함수.
	// ( 현재 활성화된 윈도우 기준이 아니라 화면 전체 기준! == MousePos 기준과 동일)
	m_AtlasTopLeft = Vec2(ImGui::GetItemRectMin().x, ImGui::GetItemRectMin().y);
	m_AtlasDownRight = Vec2(ImGui::GetItemRectMax().x, ImGui::GetItemRectMax().y);
	ImGui::Text("Atlas Top Left");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(300);
	ImGui::InputFloat2("##AtlasView_AtlasTopLeft", m_AtlasTopLeft, "%.f", ImGuiInputTextFlags_ReadOnly);

	ImGui::Text("Atlas Down Right");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(300);
	ImGui::InputFloat2("##AtlasView_AtlasDownRight", m_AtlasDownRight, "%.f", ImGuiInputTextFlags_ReadOnly);

	// GetMousePos() 함수는 화면 전체 기준 마우스 좌표를 반환하는 함수.
	Vec2 pMousePos = Vec2(ImGui::GetMousePos().x, ImGui::GetMousePos().y);
	ImGui::Text("Mouse Pos");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(300);
	ImGui::InputFloat2("##AtlasView_CurMousePos", pMousePos, "%.f", ImGuiInputTextFlags_ReadOnly);

	/*ImGui::Text("Clicked Tile Idx");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(300);
	ImGui::InputInt("##AtlasView_ClickedTileIdx", &m_ClickedTileIdx, 0, 0, ImGuiInputTextFlags_ReadOnly);*/

	//! 1-3. 아틀라스 그리드 가로 세로 값 설정하기
	ImGui::Text(u8"아틀라스 그리드 개수");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(200);
	ImGui::InputInt2("##XY", &tempGridSize[0], 1);

	ImGui::SameLine(344);
	if (ImGui::Button(u8"Grid 세팅"))
	{
		if ((0 != tempGridSize[0]) && (0 != tempGridSize[1]))
		{
			GridX = tempGridSize[0];
			GridY = tempGridSize[1];
			bWarnArr[0] = false;
		}
		else
		{
			bWarnArr[0] = true;
		}
	}

	if (true == bWarnArr[0])
	{
		ImGui::SameLine();
		ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 80, 80, 255));
		ImGui::Text(WarnMsgArr[0].c_str());
		ImGui::PopStyleColor();
	}

	//! 1-4. 그리드 생성
	if ((0 != GridX) && (0 != GridY))
	{
		Vec2 cellSize = Vec2(m_AtlasRenderWidth / GridX, m_AtlasRenderHeight / GridY);

		// Grid 가로 줄 그리기
		for (int i = 0; i <= GridY; ++i)
		{
			ImVec2 start = ImVec2(m_AtlasTopLeft.x, m_AtlasTopLeft.y + i * cellSize.y);
			ImVec2 end = ImVec2(m_AtlasDownRight.x, m_AtlasTopLeft.y + i * cellSize.y);
			ImGui::GetWindowDrawList()->AddLine(start, end, IM_COL32(255, 50, 50, 150), 2.5f);
		}

		// Grid 세로 줄 그리기
		for (int i = 0; i <= GridX; ++i)
		{
			ImVec2 start = ImVec2(m_AtlasTopLeft.x + i * cellSize.x, m_AtlasTopLeft.y);
			ImVec2 end = ImVec2(m_AtlasTopLeft.x + i * cellSize.x, m_AtlasDownRight.y);
			ImGui::GetWindowDrawList()->AddLine(start, end, IM_COL32(255, 50, 50, 150), 2.5f);
		}
	}

	// =======================================================================================
	// 마우스 휠로 Texture 확대/축소 하기
	if (0.f < ImGui::GetIO().MouseWheel && ImGui::IsWindowFocused() && ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) // == KEY_PRESSED(KEY::LCTRL)
	{
		m_ZoomScale += 0.05f;

		// 최대 3배 줌 가능
		if (3.f < m_ZoomScale)
			m_ZoomScale = 3.f;
	}
	else if (0.f > ImGui::GetIO().MouseWheel && ImGui::IsWindowFocused() && ImGui::IsKeyDown(ImGuiKey_LeftCtrl))
	{
		m_ZoomScale -= 0.05f;

		if (0.2 > m_ZoomScale)
			m_ZoomScale = 0.5f;
	}
}

void Anim2DAtlasBrowser::GetAtlasTexFromFileDialog()
{
	HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
	bool comInitialized = SUCCEEDED(hr);

	IFileOpenDialog* pFileOpen = nullptr;

	hr = CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&pFileOpen));

	if (SUCCEEDED(hr))
	{
		// 옵션 설정
		DWORD dwOptions = 0;
		if (SUCCEEDED(pFileOpen->GetOptions(&dwOptions)))
		{
			//dwOptions |= FOS_ALLOWMULTISELECT;   // 여러 파일 선택 허용
			dwOptions |= FOS_FILEMUSTEXIST;      // 실제 존재하는 파일만
			dwOptions |= FOS_PATHMUSTEXIST;      // 실제 경로만

			pFileOpen->SetOptions(dwOptions);
		}

		// 텍스쳐만 선택할 수 있도록 필터 설정
		COMDLG_FILTERSPEC filters[] = { { L"이미지 파일", L"*.png;*.jpg;*.jpeg;*.bmp;*.tga" } };

		pFileOpen->SetFileTypes(_countof(filters), filters);
		pFileOpen->SetFileTypeIndex(1); // 이 함수는 0부터 인덱스가 시작하지 않고, 1부터 시작하기 때문에 1로 지정

		hr = pFileOpen->Show(CEngine::GetInst()->GetMainWind());

		if (SUCCEEDED(hr))
		{
			// 선택한 것들 가져오기
			IShellItemArray* pItems = nullptr;
			hr = pFileOpen->GetResults(&pItems);

			if (SUCCEEDED(hr))
			{
				DWORD count = 0;
				pItems->GetCount(&count);

				for (DWORD i = 0; i < count; ++i)
				{
					IShellItem* pItem = nullptr;
					if (SUCCEEDED(pItems->GetItemAt(i, &pItem)))
					{
						PWSTR filePath = nullptr;
						if (SUCCEEDED(pItem->GetDisplayName(SIGDN_FILESYSPATH, &filePath)))
						{
							m_SelectedAtlasTex = CAssetMgr::GetInst()->FindAsset<CTexture>(CPathMgr::GetRelativePath(filePath));
							CoTaskMemFree(filePath);
						}
						pItem->Release();
					}
				}
				pItems->Release();
			}
		}
		pFileOpen->Release();
	}

	if (comInitialized)
		CoUninitialize();
}