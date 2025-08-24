#include "pch.h"
#include "AssetUI.h"


AssetUI::AssetUI(const string& _Title, const string& _ID, ASSET_TYPE _Type)
	: EditorUI(_Title, _ID)
	, m_Type(_Type)
{
}

AssetUI::~AssetUI()
{
}