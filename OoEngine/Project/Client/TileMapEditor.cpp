#include "pch.h"
#include "TileMapEditor.h"

TileMapEditor::TileMapEditor()
	: EditorUI("TileMapEditor", "##TileMapEditor")
{
}

TileMapEditor::~TileMapEditor()
{
}

void TileMapEditor::render_tick()
{
	if (ImGui::BeginMenuBar())
	{
		ImGui::EndMenuBar();
	}
}
