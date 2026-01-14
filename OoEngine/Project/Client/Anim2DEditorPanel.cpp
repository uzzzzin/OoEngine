#include "pch.h"
#include "Anim2DEditorPanel.h"

#include "Anim2DEditor.h"

Anim2DEditorPanel::Anim2DEditorPanel(const string& _Name, const string& _ID)
	:EditorUI(_Name, _ID)
	, m_OwnerEditor(nullptr)
	, m_Target(nullptr)
{
}

Anim2DEditorPanel::~Anim2DEditorPanel()
{
}

