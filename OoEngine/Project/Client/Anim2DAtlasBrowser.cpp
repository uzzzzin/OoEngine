#include "pch.h"
#include "Anim2DAtlasBrowser.h"
#include "Anim2DEditor.h"
#include "Anim2DTimeline.h"

Anim2DAtlasBrowser::Anim2DAtlasBrowser()
	: Anim2DEditorPanel("AtlasBrowser", "##Anim2DAtalsBrowser")
	, m_DefaultScale(300.f)
	, m_ZoomScale(1.f)
	, GridX(0)
	, GridY(0)
	, m_ClickedCellIdx(-1)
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
	//- 마우스 더블클릭하면, 클릭한 셀의 인덱스를 알아냄 -> 인덱스는 아틀라스 텍스쳐 기준
	//- 클릭된 셀은 색칠 (vector)
	// ======================================================================================

	//! 1-1. 아틀라스 텍스쳐 고르기
	// Atlas Texture가 선택되지 않았다면 파일탐색기 열어서 Atlas Texture 선택
	if (nullptr == GetOwnerEditor()->GetSelectedAtlasTex())
	{
		if (ImGui::Button(u8"Atlas Texture 선택", ImVec2(200, 24)))
		{
			GetAtlasTexFromFileDialog();
		}
		return;
	}

	//! 1-2. 아틀라스 텍스쳐 보기
	// 원본 아틀라스 텍스쳐 사이즈
	float tex_width = GetOwnerEditor()->GetSelectedAtlasTex()->GetWidth();
	float tex_height = GetOwnerEditor()->GetSelectedAtlasTex()->GetHeight();

	float ratio = tex_height / tex_width;

	// UI에 보여질 텍스쳐 사이즈
	m_AtlasRenderWidth = m_DefaultScale * m_ZoomScale; // 휠 배율 적용
	m_AtlasRenderHeight = m_AtlasRenderWidth * ratio;

	ImGui::Image(GetOwnerEditor()->GetSelectedAtlasTex()->GetSRV().Get(), ImVec2(m_AtlasRenderWidth, m_AtlasRenderHeight), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f));

	// GetItemRectMin() 함수는 가장 최근에 추가된 ImGui 아이템의 좌상단 좌표를 반환하는 함수.
	// GetItemRectMax() 함수는 가장 최근에 추가된 ImGui 아이템의 우하단 좌표를 반환하는 함수.
	// ( 현재 활성화된 윈도우 기준이 아니라 화면 전체 기준! == MousePos 기준과 동일)
	m_AtlasTopLeft = Vec2(ImGui::GetItemRectMin().x, ImGui::GetItemRectMin().y);
	m_AtlasDownRight = Vec2(ImGui::GetItemRectMax().x, ImGui::GetItemRectMax().y);
	ImGui::Text("Atlas Top Left");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(300);
	ImGui::InputFloat2("##AtlasBrowser_AtlasTopLeft", m_AtlasTopLeft, "%.f", ImGuiInputTextFlags_ReadOnly);

	ImGui::Text("Atlas Down Right");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(300);
	ImGui::InputFloat2("##AtlasBrowser_AtlasDownRight", m_AtlasDownRight, "%.f", ImGuiInputTextFlags_ReadOnly);

	// GetMousePos() 함수는 화면 전체 기준 마우스 좌표를 반환하는 함수.
	Vec2 pMousePos = Vec2(ImGui::GetMousePos().x, ImGui::GetMousePos().y);
	ImGui::Text("Mouse Pos");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(300);
	ImGui::InputFloat2("##AtlasBrowser_CurMousePos", pMousePos, "%.f", ImGuiInputTextFlags_ReadOnly);

	ImGui::Text("Clicked Cell Idx");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(300);
	ImGui::InputInt("##AtlasBrowser_ClickedCellIdx", &m_ClickedCellIdx, 0, 0, ImGuiInputTextFlags_ReadOnly);
	ImGui::SameLine();
	ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 80, 80, 255));
	ImGui::Text(u8"-1은 클릭되지 않은 상태");
	ImGui::PopStyleColor();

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

			// 애님 프레임들의 SliceSize를 여기서 결정
			// Timeline에게 값 넘겨줌.
			Vec2 pSliceSize = Vec2(GetOwnerEditor()->GetSelectedAtlasTex()->GetWidth() / GridX, GetOwnerEditor()->GetSelectedAtlasTex()->GetHeight() / GridY);
			CImGuiMgr::GetInst()->FindEditorUI<Anim2DTimeline>("Timeline")->SetSliceSize(pSliceSize);
		}
		else
		{
			bWarnArr[0] = true;
		}
	}

	ImGui::SameLine(412);
	if (ImGui::Button(u8"Grid, Anim 선택 초기화"))
	{
		ResetAtlasBrowser();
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

	//! 2-1. 마우스 더블클릭하면, 클릭한 셀의 인덱스를 알아냄
	// (인덱스는 아틀라스 텍스쳐 기준)
	if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
	{
		m_ClickedCellIdx = GetClickedCellIndex();

		// 올바른 클릭이라면 
		if (-1 != m_ClickedCellIdx)
		{
			GetOwnerEditor()->AddVecClickedCellIdx(m_ClickedCellIdx);
			m_ClickedCellIdx = -1;
		}
	}

	//! 2-2. 클릭된 셀들의 벡터에 담긴 인덱스 부분들을 사각형으로 색칠
	if (0 != GetOwnerEditor()->GetVecClickedIdx().size())
	{
		for (int i = 0; i < GetOwnerEditor()->GetVecClickedIdx().size(); ++i)
		{
			FillClickedCellRect(GetOwnerEditor()->GetVecClickedIdx()[i]);
		}
	}
}

void Anim2DAtlasBrowser::DeActivate()
{
	m_ZoomScale = 1.f;

	tempGridSize[0] = 0;
	tempGridSize[1] = 0;

	GridX = 0;
	GridY = 0;

	m_ClickedCellIdx = -1;
}

int Anim2DAtlasBrowser::GetClickedCellIndex()
{
	// 화면 전체 기준 마우스 좌표를 알아냄
	Vec2 pScreenMousePos = Vec2(ImGui::GetMousePos().x, ImGui::GetMousePos().y);

	// 아틀라스 좌상단 좌표(화면 전체 기준)와 현재 마우스 위치(화면 전체 기준)의 offset
	Vec2 offsetMousePos = pScreenMousePos - m_AtlasTopLeft;

	//// Atlas Browser에서 렌더링중인 아틀라스 텍스쳐의 크기는
	//// 원본 아틀라스의 크기 * 줌 스케일 (가로 기준) 이다.
	//// 이 값을 원본 아틀라스

	// 렌더링 기준 아틀라스 텍스쳐의 셀 한 칸의 크기
	 Vec2 cellSize = Vec2(m_AtlasRenderWidth / GridX, m_AtlasRenderHeight / GridY);

	 // 클릭된 셀의 행과 열을 알아냄
	 int Col = (int)(offsetMousePos.x / cellSize.x);
	 int Row = (int)(offsetMousePos.y / cellSize.y);

	 // 아틀라스 텍스쳐 밖을 클릭했다면 클릭을 씹어버림.
	 if (offsetMousePos.x < 0.f || offsetMousePos.y < 0.f ||
		 GridX <= Col || GridY <= Row)
	 {
		 if (false == ImGui::IsWindowFocused())  // 다른 창에 있을 때도 클릭을 씹어야 함.
			 return -1; // 클릭 무효

		 return -1;
	 }

	 m_ClickedCellIdx = GridX * Row + Col;
	 return m_ClickedCellIdx;
}

void Anim2DAtlasBrowser::FillClickedCellRect(int _idx)
{
	// 인자로 들어온 인덱스가 아틀라스 텍스쳐에서 몇 행 몇 열 인지 구한다.
	int Row = _idx / GridX;
	int Col = _idx % GridX;

	// Cell 한 칸의 크기
	ImVec2 cellSize = ImVec2(m_AtlasRenderWidth / GridX, m_AtlasRenderHeight / GridY);

	// 클릭된 인덱스에 해당하는 셀의 색칠되는 사각형의 위치 구하기
	ImVec2 topLeft = ImVec2(Col * cellSize.x + m_AtlasTopLeft.x, Row * cellSize.y + m_AtlasTopLeft.y);
	ImVec2 downRight = ImVec2((Col + 1) * cellSize.x + m_AtlasTopLeft.x, (Row + 1) * cellSize.y + m_AtlasTopLeft.y);

	// 그려라
	ImGui::GetWindowDrawList()->AddRectFilled(topLeft, downRight, IM_COL32(255, 255, 0, 200), 16.f);
}

void Anim2DAtlasBrowser::ResetAtlasBrowser()
{
	GridX = 0;
	GridY = 0;
	tempGridSize[0] = 0;
	tempGridSize[1] = 0;

	GetOwnerEditor()->ResetVecClickedCellIdx();
	CImGuiMgr::GetInst()->FindEditorUI<Anim2DTimeline>("Timeline")->ResetTimeline();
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
							GetOwnerEditor()->SetSelectedAtlasTex(CAssetMgr::GetInst()->FindAsset<CTexture>(CPathMgr::GetRelativePath(filePath)));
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

void Anim2DAtlasBrowser::LoadAnimFrmData()
{
	Ptr<CTexture> pAtlasTex = GetOwnerEditor()->GetSelectedAtlasTex();
	vector<tAnimFrm>& pFrms = GetOwnerEditor()->GetVecAnimFrms(); // UV 기준으로 값이 들어있는 상태

	// 그리드 알아내기
	for (int i = 0; i < pFrms.size(); ++i)
	{
		// UV -> 픽셀
		pFrms[i].vSliceSize *= Vec2(pAtlasTex->GetWidth(), pAtlasTex->GetHeight()); // UV로 들어있는 값을 픽셀값으로 변경
	}
	
	GridX = pAtlasTex->GetWidth() / pFrms[0].vSliceSize.x;
	GridY = pAtlasTex->GetHeight() / pFrms[0].vSliceSize.y;

	tempGridSize[0] = GridX;
	tempGridSize[1] = GridY;

	// 그리드에서 어떤 프레임을 선택했는지 알아내기
	// LeftTop 이용하기
	for (int i = 0; i < pFrms.size(); ++i)
	{
		// UV -> 픽셀
		pFrms[i].vLeftTop *= Vec2(pAtlasTex->GetWidth(), pAtlasTex->GetHeight());
		pFrms[i].vOffset *= Vec2(pAtlasTex->GetWidth(), pAtlasTex->GetHeight());

		int row = pFrms[i].vLeftTop.y / pFrms[i].vSliceSize.y;
		int col = pFrms[i].vLeftTop.x / pFrms[i].vSliceSize.x;

		int clickedIdx = GridX * row + col;

		GetOwnerEditor()->AddVecClickedCellIdx(clickedIdx);
	}
}