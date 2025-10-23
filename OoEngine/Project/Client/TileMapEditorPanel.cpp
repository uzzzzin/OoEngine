#include "pch.h"
#include "TileMapEditorPanel.h"

TileMapEditorPanel::TileMapEditorPanel(const string& _Name, const string& _ID)
	: EditorUI(_Name, _ID)
	, m_Owner(nullptr)
{
}

TileMapEditorPanel::~TileMapEditorPanel()
{
}