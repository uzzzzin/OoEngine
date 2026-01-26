#include "pch.h"
#include "Anim2DEditor.h"

#include "Anim2DAtlasBrowser.h"
#include "Anim2DTimeline.h"
#include "Anim2DPreview.h"

Anim2DEditor::Anim2DEditor()
	: EditorUI("Anim2DEditor", "##Anim2DEditor")
	, m_Panel{}
	, m_PrevActive{}
{
	m_Panel[ANIM2D_ATLAS_BROWSER] = CImGuiMgr::GetInst()->FindEditorUI<Anim2DAtlasBrowser>("AtlasBrowser");
	m_Panel[ANIM2D_TIMELINE] = CImGuiMgr::GetInst()->FindEditorUI<Anim2DTimeline>("Timeline");
	m_Panel[ANIM2D_PREVIEW] = CImGuiMgr::GetInst()->FindEditorUI<Anim2DPreview>("Preview");

	for (UINT i = 0; i < 3; ++i)
	{
		m_Panel[i]->SetActive(true);
		m_Panel[i]->SetOwnerEditor(this);
	}
}

Anim2DEditor::~Anim2DEditor()
{
}

void Anim2DEditor::render_tick()
{
	bool IsActive[3] = { m_Panel[ANIM2D_ATLAS_BROWSER]->IsActive(), m_Panel[ANIM2D_TIMELINE]->IsActive(), m_Panel[ANIM2D_PREVIEW]->IsActive() };

	if (ImGui::BeginMenuBar())
	{
		if (ImGui::BeginMenu("View##Anim2DEditor"))
		{
			if (ImGui::MenuItem("AtlasBrowser##Anim2DEditor", nullptr, &IsActive[ANIM2D_ATLAS_BROWSER]))
			{
				m_Panel[ANIM2D_ATLAS_BROWSER]->SetActive(IsActive[ANIM2D_ATLAS_BROWSER]);
			}

			if (ImGui::MenuItem("Timeline##Anim2DEditor", nullptr, &IsActive[ANIM2D_TIMELINE]))
			{
				m_Panel[ANIM2D_TIMELINE]->SetActive(IsActive[ANIM2D_TIMELINE]);
			}

			if (ImGui::MenuItem("Preview##Anim2DEditor", nullptr, &IsActive[ANIM2D_PREVIEW]))
			{
				m_Panel[ANIM2D_PREVIEW]->SetActive(IsActive[ANIM2D_PREVIEW]);
			}

			ImGui::EndMenu();
		}

		ImGui::EndMenuBar();
	}

	/*if (nullptr == m_Target)
		return;*/

	//! Test용 타겟 이름 확인
	//ImGui::Text(ToString(m_Target->GetOwner()->GetName()).c_str());
}

void Anim2DEditor::Activate()
{
	// 이전에 켜져있던 창만, 활성화
	for (int i = 0; i < 3; ++i)
	{
		if (true == m_PrevActive[i])
			m_Panel[i]->SetActive(true);
	}
}

void Anim2DEditor::DeActivate()
{
	for (int i = 0; i < 3; ++i)
	{
		// Editor 창이 비활성화 될 때
		// 켜져있던 창들을 기록해둠.
		m_PrevActive[i] = m_Panel[i]->IsActive();
		// Editor 창이 꺼졌으니, 자식 창들도 모두 비활성화
		m_Panel[i]->SetActive(false);
	}

	// 에디터가 꺼질 때, 에디터와 에디터 패널들의 타겟도 비워둠.
	SetTarget(nullptr);

	// 세팅 초기화
	m_AnimKey[0] = '\0';
	m_SelectedAtlasTex = nullptr;
	m_vecClickedCellIdx.clear();
	m_vecAnimFrms.clear();
	m_vecFrmRender.clear();
}

void Anim2DEditor::SetTarget(CGameObject* _Target)
{
	m_Target = _Target;
	
	for (int i = 0; i < 3; ++i)
	{
		m_Panel[i]->SetTarget(_Target);
	}
}

void Anim2DEditor::LoadAnimFrmData()
{
	CAnim* pAnim = m_Target->Animator2D()->FindAnim(ToWString(string(m_AnimKey)));

	m_SelectedAtlasTex = pAnim->GetAtlasTex();
	m_vecAnimFrms = pAnim->GetVecFrm();


	// 해당 패널에서의 데이터를 가져옵니다
	for (int i = 0; i < 3; ++i)
	{
		m_Panel[i]->LoadAnimFrmData();
	}
}