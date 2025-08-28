#include "pch.h"
#include "Inspector.h"

#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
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

#include "MeshUI.h"
#include "MeshDataUI.h"
#include "MaterialUI.h"
#include "TextureUI.h"
#include "PrefabUI.h"
#include "SoundUI.h"
#include "GraphicsShaderUI.h"
#include "ComputerShaderUI.h"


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

	for (UINT i = 0; i < (UINT)COMPONENT_TYPE::END; ++i)
	{
		// 해당 UI가 아직 생성되지 않았을 수도 있음.
		if (nullptr == m_arrComUI[i])
			continue;

		// 컴포넌트 UI에 TargetGO를 세팅해줌.
		m_arrComUI[i]->SetTarget(m_TargetGO);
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

void Inspector::render_tick()
{
	ImGui::Text(u8"한글은 u8을 앞에 붙이면 돼요");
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

	for (UINT i = 0; i < (UINT)ASSET_TYPE::END; ++i)
	{
		if (nullptr == m_arrAssetUI[i])
			continue;

		m_arrAssetUI[i]->SetActive(false);
		m_arrAssetUI[i]->SetShowSeparator(true);
		AddChildUI(m_arrAssetUI[i]);

	}
}
