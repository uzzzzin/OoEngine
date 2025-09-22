#pragma once

class CLevel;
class CLayer;
class CGameObject;

class CLevelSaveLoad
{
public:
	static void SaveLevel(CLevel* _Level, const wstring& _FilePath); // 최종경로
	static void SaveLayer(CLayer* _Layer, FILE* _File);
	static void SaveGameObject(CGameObject* _GO, FILE* _File);

	static CLevel* LoadLevel(const wstring& _FilePath); // 최종 경로
	static void LoadLayer(CLayer* _Layer, FILE* _File);
	static CGameObject* LoadGameObject(FILE* _File);

};

