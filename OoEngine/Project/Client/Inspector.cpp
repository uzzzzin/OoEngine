#include "pch.h"
#include "Inspector.h"

#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CLayer.h>
#include <Engine/CGameObject.h>
#include <Engine/components.h>

#include "TransformUI.h"
#include "MeshRenderUI.h"
#include "Animator2DUI.h"
#include "CameraUI.h"
#include "Collider2DUI.h"
#include "Light2DUI.h"
#include "TileMapUI.h"
#include "ParticleSystemUI.h"
#include "ScriptUI.h"
#include "StateMachineUI.h"
#include "MovementUI.h"

#include "MeshUI.h"
#include "MeshDataUI.h"
#include "MaterialUI.h"
#include "TextureUI.h"
#include "PrefabUI.h"
#include "SoundUI.h"
#include "GraphicsShaderUI.h"
#include "ComputerShaderUI.h"
#include "FSMUI.h"

Inspector::Inspector()
	:EditorUI("Inspector", "##Inspector")
	, m_TargetGO(nullptr)
{
	// ComponentUI 생성
	CreateComponentUI();

	// AssetUI 생성
	CreateAssetUI();
}

Inspector::~Inspector()
{
}

void Inspector::SetTargetGO(CGameObject* _GO)
{
	// AssetUI 비활성화시킴
	if (nullptr != m_TargetAsset)
	{
		m_arrAssetUI[(UINT)m_TargetAsset->GetType()]->SetActive(false);
		m_TargetAsset = nullptr;
	}

	m_TargetGO = _GO;

	// Component
	for (UINT i = 0; i < (UINT)COMPONENT_TYPE::END; ++i)
	{
		// 해당 UI가 아직 생성되지 않았을 수도 있음.
		if (nullptr == m_arrComUI[i])
			continue;

		// 컴포넌트 UI에 TargetGO를 세팅해줌.
		m_arrComUI[i]->SetTarget(m_TargetGO);
	}

	// Script
	// 현재 타겟의 ScriptUI를 보여주어야 하기 때문에, 원래 켜져있던 ScriptUI들은 다 끔.
	for (size_t i = 0; i < m_vecScriptUI.size(); ++i)
	{
		m_vecScriptUI[i]->SetActive(false);
	}

	if (nullptr != m_TargetGO)
	{
		// TargetGO에 맞춰 ScriptUI 생성
		const vector<CScript*>& vecScripts = m_TargetGO->GetScripts();
		int bResize = ResizeScriptUI(vecScripts.size());

		// GO가 가진 스크립트로 세팅하고 활성화
		for (size_t i = 0; i < vecScripts.size(); ++i)
		{
			m_vecScriptUI[i]->SetScript(vecScripts[i]);
			m_vecScriptUI[i]->SetActive(true);
		}
	}
}

bool Inspector::ResizeScriptUI(int _Size)
{
	// 타겟의 Script 개수가 현재 Inspector가 가진 Script 개수보다 많을 때,
	// Inspector의 ScriptUI를 더 늘려줘야 함.

	if (_Size > m_vecScriptUI.size())
	{
		int AddSize = _Size - m_vecScriptUI.size();

		for (int i = 0; i < AddSize; ++i)
		{
			ScriptUI* pScriptUI = new ScriptUI;
			pScriptUI->SetActive(false);
			AddChildUI(pScriptUI);
			m_vecScriptUI.push_back(pScriptUI);
		}

		// Size 변경이 있었음.
		return true;
	}
	else
	{
		// Size 변경이 없음.
		return false;
	}
}

void Inspector::SetTargetAsset(Ptr<CAsset> _Asset)
{
	// 모든 ComponentUI들을 비활성화시킴
	SetTargetGO(nullptr);

	// 타겟 애셋 지정
	m_TargetAsset = _Asset;

	// 모든 AssetUI 비활성화
	for (UINT i = 0; i < (UINT)ASSET_TYPE::END; ++i)
	{
		if (nullptr == m_arrAssetUI[i])
			continue;
			
		m_arrAssetUI[i]->SetActive(false);
	}

	// 타겟 애셋이 nullptr이면 별 일 없이 return
	if (nullptr == m_TargetAsset)
		return;

	// 타겟 애셋에 해당하는 AssetUI를 활성화
	ASSET_TYPE TargetAssetType = m_TargetAsset->GetType();
	m_arrAssetUI[(UINT)TargetAssetType]->SetActive(true);
	m_arrAssetUI[(UINT)TargetAssetType]->SetTarget(m_TargetAsset);
}

void Inspector::LayerUI()
{
	if (nullptr != m_TargetGO)
	{	
		ImGui::BeginGroup();
		{
			ImGui::Text("Layer");
			ImGui::SameLine(90);
			ImGui::SetNextItemWidth(ImGui::GetWindowSize().x - 4 - 120);

			// 벡터에 레이어 이름 채우기
			vector<string> LayerNames;
			for (int i = 0; i < LAYER_MAX; ++i)
			{
				string name = "[";
				name += std::to_string(i);
				name += "] : ";
				name += ToString(CUR_LEVEL->GetLayer(i)->GetName());
				LayerNames.push_back(name);
			}

			int item_current_idx = m_TargetGO->GetLayerIdx();
			int item_prev_idx = item_current_idx;

			// 콤보 박스 열기
			if (ImGui::BeginCombo("##CheckLayerList", LayerNames[item_current_idx].c_str()))
			{
				for (int i = 0; i < LayerNames.size(); i++)
				{
					const bool is_selected = (item_current_idx == i);

					if (ImGui::Selectable(LayerNames[i].c_str(), is_selected))
						item_current_idx = i;

					if (is_selected)
						ImGui::SetItemDefaultFocus();
				}
				ImGui::EndCombo();
			}

			// 콤보박스 셀렉트 변경이 있었다면 해당 레이어로 변경 
			if (item_prev_idx != item_current_idx)
				m_TargetGO->ChangeLayer(item_current_idx);
			item_prev_idx = item_current_idx;

			LayerNames.clear();
			ImGui::EndGroup();
		}
	}
}

void Inspector::render_tick()
{
	LayerUI();
}

void Inspector::CreateComponentUI()
{
	m_arrComUI[(UINT)COMPONENT_TYPE::TRANSFORM] = new TransformUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::ANIMATOR2D] = new Animator2DUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::CAMERA] = new CameraUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::COLLIDER2D] = new Collider2DUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::LIGHT2D] = new Light2DUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::MESHRENDER] = new MeshRenderUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::TILEMAP] = new TileMapUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::PARTICLESYSTEM] = new ParticleSystemUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::STATEMACHINE] = new StateMachineUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::MOVEMENT] = new MovementUI;


	for (UINT i = 0; i < (UINT)COMPONENT_TYPE::END; ++i)
	{
		if (nullptr == m_arrComUI[i]) // 미구현된 ComponentUI는 넘어가기
			continue;

		m_arrComUI[i]->SetActive(false);
		m_arrComUI[i]->SetShowSeparator(true);
		AddChildUI(m_arrComUI[i]);
	}
}

void Inspector::CreateAssetUI()
{
	m_arrAssetUI[(UINT)ASSET_TYPE::MESH] = new MeshUI;
	m_arrAssetUI[(UINT)ASSET_TYPE::MESHDATA] = new MeshDataUI;
	m_arrAssetUI[(UINT)ASSET_TYPE::MATERIAL] = new MaterialUI;
	m_arrAssetUI[(UINT)ASSET_TYPE::TEXTURE] = new TextureUI;
	m_arrAssetUI[(UINT)ASSET_TYPE::PREFAB] = new PrefabUI;
	m_arrAssetUI[(UINT)ASSET_TYPE::SOUND] = new SoundUI;
	m_arrAssetUI[(UINT)ASSET_TYPE::GRAPHICS_SHADER] = new GraphicsShaderUI;
	m_arrAssetUI[(UINT)ASSET_TYPE::COMPUTE_SHADER] = new ComputerShaderUI;
	m_arrAssetUI[(UINT)ASSET_TYPE::FSM] = new FSMUI;

	for (UINT i = 0; i < (UINT)ASSET_TYPE::END; ++i)
	{
		if (nullptr == m_arrAssetUI[i])
			continue;

		m_arrAssetUI[i]->SetActive(false);
		m_arrAssetUI[i]->SetShowSeparator(true);
		AddChildUI(m_arrAssetUI[i]);

	}
}
