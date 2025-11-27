#include "pch.h"
#include "AtlasMaker.h"

#include <Engine/CEngine.h>

#include "CImGuiMgr.h"
#include "ListUI.h"

AtlasMaker::AtlasMaker()
	: EditorUI("AtlasMaker", "##AtlasMaker")
	, XCount(1)
	, YCount(1)
<<<<<<< HEAD
	, startOffset(180)
=======
	, startOffset(195)
>>>>>>> develop
	, nextItemWidth(140)
	, WindowFullSizeX(0)
{
}

AtlasMaker::~AtlasMaker()
{
}

void AtlasMaker::DeActivate()
{
	m_vecTex.clear();
}

void AtlasMaker::render_tick()
{
	WindowFullSizeX = ImGui::GetWindowSize().x - 4 - 1100; // (4는 오프셋)

	//! Debug용 ---------------------------------------------------------------------------------
	Vec2 MousePos = Vec2(ImGui::GetMousePos().x, ImGui::GetMousePos().y);
	ImGui::Text(u8"Mouse Position");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	ImGui::InputFloat2("##Mouse Position", MousePos, "%.f", ImGuiInputTextFlags_ReadOnly);
	//! -----------------------------------------------------------------------------------------

	if (0 != m_vecTex.size() && XCount >= m_vecTex.size()) // XCount를 늘려 필요없게 아틀라스를 키우는 걸 막음
		XCount = m_vecTex.size();

	ImGui::Text(u8"가로에 배치되는 텍스쳐 개수");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	ImGui::InputInt("##XCount", &XCount);

<<<<<<< HEAD
=======
	ImGui::Text(u8"저장될 파일명 (ex : temp.png)");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	static char buf[255];
	strncpy_s(buf, ToString(fileName).c_str(), sizeof(buf));
	if (ImGui::InputText("##AtlasTexfileName", buf, sizeof(buf)))
	{
		string buff = buf;   // 입력이 변경되면 std::string에 반영

		if (nullptr != CAssetMgr::GetInst()->FindAsset<CTexture>(L"texture\\" + ToWString(buff)))
		{
			fileName = L"";
		}
		else
		{
			fileName = ToWString(buff);
		}
	}

	ImGui::SameLine();
	ImGui::Text(u8"동일한 파일이 있다면, 저장 불가!");

>>>>>>> develop
	ImGui::Separator();

	//! 파일탐색기 열어서 아틀라스에 넣을 파일의 경로 가져오기
	if (true == m_vecTex.empty())
	{
		if (ImGui::Button(u8"Atlas source 선택", ImVec2(200, 24)))
		{
			GetAtlasSourceFromFileDialog();
		}
	}
	else
	{
		//! 파일들의 해상도 중 최대 해상도 보여주기 (이 수치를 기준으로 아틀라스 텍스쳐 만들 예정) ReadOnly
		// x, y 각각의 최대 해상도 구하기
		for (int i = 0; i < m_vecTex.size(); ++i)
		{
			if (m_vecTex[i]->GetWidth() > MaxSize.x)
			{
				MaxSize.x = m_vecTex[i]->GetWidth();
			}
			
			if (m_vecTex[i]->GetHeight() > MaxSize.y)
			{
				MaxSize.y = m_vecTex[i]->GetHeight();
			}
		}

		int TexCount = m_vecTex.size();
		ImGui::Text(u8"선택된 파일 개수");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
		ImGui::InputInt("##TexCount", &TexCount, 0, ImGuiInputTextFlags_ReadOnly);

		YCount = m_vecTex.size() / XCount;
		(m_vecTex.size() % XCount) == 0 ? YCount : YCount += 1; // 나머지가 있는 것 까지 고려

		int XY[2] = {XCount, YCount};
		ImGui::Text(u8"아틀라스 그리드 칸 개수");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
		ImGui::InputInt2("##XY", &XY[0], 1);

		ImGui::Text(u8"선택된 파일들 중 최대 해상도");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
		ImGui::InputFloat2("##MaxSize", MaxSize, "%.f", ImGuiInputTextFlags_ReadOnly);
		if (ImGui::IsItemHovered())
		{
			ImGui::BeginTooltip();
			ImGui::Text(u8"(아틀라스 텍스쳐의 한 칸 크기가 됩니다.)");
			ImGui::EndTooltip();
		}

		ImGui::SameLine(WindowFullSizeX + 5);
<<<<<<< HEAD
		if (ImGui::Button(u8"Atlas source 재선택", ImVec2(200, 24)))
		{
			m_vecTex.clear();
			GetAtlasSourceFromFileDialog();
		}

=======
		if (ImGui::Button(u8"Setting Reset", ImVec2(200, 24))) // 아틀라스 텍스쳐 세팅 변경
		{
			buf[0] = '\0';
			fileName = L"";
			m_vecTex.clear();
			m_AtlasTex = nullptr;
		}

		ImGui::SameLine(WindowFullSizeX + 210);
		if (ImGui::Button(u8"Atlas source 재선택", ImVec2(200, 24)))
		{
			buf[0] = '\0';
			fileName = L"";
			m_vecTex.clear();
			m_AtlasTex = nullptr;
			GetAtlasSourceFromFileDialog();
		}

		ImGui::SameLine(WindowFullSizeX + 415);
		if (ImGui::Button(u8"Atlas Texture 저장", ImVec2(200, 24))) // 아틀라스 텍스쳐를 파일로 저장
		{
			if (nullptr != m_AtlasTex)
			{
				wstring name = L"texture\\";
				name += fileName;
				m_AtlasTex->SaveToFile(name); // 파일탐색기에서 추후에 파일명을 변경하던지..
			}
		}

>>>>>>> develop
		ImGui::Separator();

		m_AtlasTopLeft = Vec2(ImGui::GetCursorScreenPos().x, ImGui::GetCursorScreenPos().y);
		m_AtlasDownRight = m_AtlasTopLeft + Vec2(MaxSize.x * XCount, MaxSize.y * YCount); // TopLeft + (한 칸 * 칸 개수)

<<<<<<< HEAD
		// Grid 가로 줄 그리기
		for (int i = 0; i <= YCount; ++i)
		{
			ImVec2 start = ImVec2(m_AtlasTopLeft.x, m_AtlasTopLeft.y + i * MaxSize.y);
			ImVec2 end = ImVec2(m_AtlasDownRight.x, m_AtlasTopLeft.y + i * MaxSize.y);
			ImGui::GetWindowDrawList()->AddLine(start, end, IM_COL32(255, 50, 50, 150), 2.5f);
		}

		// Grid 세로 줄 그리기
		for (int i = 0; i <= XCount; ++i)
		{
			ImVec2 start = ImVec2(m_AtlasTopLeft.x + i * MaxSize.x, m_AtlasTopLeft.y);
			ImVec2 end = ImVec2(m_AtlasTopLeft.x + i * MaxSize.x, m_AtlasDownRight.y);
			ImGui::GetWindowDrawList()->AddLine(start, end, IM_COL32(255, 50, 50, 150), 2.5f);
		}

		//TODO 텍스쳐들을 이어붙이기


		//TODO 드래그해서 사진 바뀔 수 있도록

		//TODO 저장 버튼 누르기 -> 텍스쳐로 저장
=======
		if(0 != m_vecTex.size())
		{
			// 엔진 전용 텍스쳐 애셋으로 만들기
			wstring name = L"texture\\";
			name += fileName;
			m_AtlasTex = CAssetMgr::GetInst()->CreateAtlasTexture(name, m_vecTex, MaxSize,
				MaxSize.x * XCount, MaxSize.y * YCount, DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET);

			// 이미지 띄우기
			ImGui::Image(m_AtlasTex->GetSRV().Get(), ImVec2(m_AtlasTex->GetWidth(), m_AtlasTex->GetHeight()), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f));

			// Grid 가로 줄 그리기
			for (int i = 0; i <= YCount; ++i)
			{
				ImVec2 start = ImVec2(m_AtlasTopLeft.x, m_AtlasTopLeft.y + i * MaxSize.y);
				ImVec2 end = ImVec2(m_AtlasDownRight.x, m_AtlasTopLeft.y + i * MaxSize.y);
				ImGui::GetWindowDrawList()->AddLine(start, end, IM_COL32(255, 50, 50, 150), 2.5f);
			}

			// Grid 세로 줄 그리기
			for (int i = 0; i <= XCount; ++i)
			{
				ImVec2 start = ImVec2(m_AtlasTopLeft.x + i * MaxSize.x, m_AtlasTopLeft.y);
				ImVec2 end = ImVec2(m_AtlasTopLeft.x + i * MaxSize.x, m_AtlasDownRight.y);
				ImGui::GetWindowDrawList()->AddLine(start, end, IM_COL32(255, 50, 50, 150), 2.5f);
			}
		}
>>>>>>> develop
	}
}

void AtlasMaker::GetAtlasSourceFromFileDialog()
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
			dwOptions |= FOS_ALLOWMULTISELECT;   // 여러 파일 선택 허용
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
							m_vecTex.emplace_back(CAssetMgr::GetInst()->FindAsset<CTexture>(CPathMgr::GetRelativePath(filePath)));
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