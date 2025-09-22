#pragma once

class CGameObject;
class CLevel;
class CAsset;

namespace GamePlayStatic
{
	bool IsValid(CGameObject*& _GO); // GO의 유효성 검사 func
	void ChangeLevel(CLevel* _NextLevel, LEVEL_STATE _NextLevelState);
	void ChangeLevelState(LEVEL_STATE _NextLevelState);
	void SpawnGameObject(CGameObject* _Target, int _LayerNum);
	void DestroyGameObject(CGameObject* _Target);
	void DeleteAsset(Ptr<CAsset> _Asset);

	void DrawDebugRect(const Matrix& _WorldMat, Vec3 _Color, bool _bDepthTest, float _LifeTime = 0.f);
	void DrawDebugRect(Vec3 _vWorldPos, Vec3 _vWorldScale, Vec3 _vWorldRot, Vec3 _Color, bool _bDepthTest, float _LifeTime = 0.f);
	void DrawDebugCircle(Vec3 _vWorldPos, float _fRadius, Vec3 _Color, bool _bDepthTest, float _LifeTime = 0.f);
	void DrawDebugCross(Vec3 _vWorldPos, float _fScale, Vec3 _Color, bool _bDepthTest, float _Duration = 0.f);

	string WStringToString(const wstring& wstr);

}

string ToString(const wstring& _str);
wstring ToWString(const string& _str);

void SaveWString(const wstring& _Str, FILE* _File);
void LoadWString(wstring& _str, FILE* _File);


template<typename T>
inline void SaveAssetRef(_In_ Ptr<T> _Asset, FILE* _File)
{
	bool bUse = _Asset.Get();
	_Asset == nullptr ? bUse = false : bUse = true;
	fwrite(&bUse, sizeof(bool), 1, _File);

	if (bUse)
	{
		SaveWString(_Asset->GetKey(), _File);
		SaveWString(_Asset->GetRelativePath(), _File);
	}
}

#include "CAssetMgr.h"

template<typename T>
inline void LoadAssetRef(_Out_ Ptr<T>& _Asset, FILE* _File)
{
	bool bUse = 0;
	fread(&bUse, sizeof(bool), 1, _File);

	if (bUse)
	{
		wstring strKey, strRelativePath;

		LoadWString(strKey, _File);
		LoadWString(strRelativePath, _File);

		_Asset = CAssetMgr::GetInst()->Load<T>(strKey, strRelativePath);
	}
}

template<typename T, UINT SIZE>
void Delete_Array(T* (&Arr)[SIZE])
{
	for (int i = i = 0; i < SIZE; ++i)
	{
		if (nullptr != Arr[i])
		{
			delete Arr[i];
			Arr[i] = nullptr;
		}
	}
}

template<typename T>
void Delete_Vec(vector<T*>& _vec)
{
	for (size_t i = 0; i < _vec.size(); ++i)
	{
		if (nullptr != _vec[i])
			delete _vec[i];
	}

	_vec.clear();
}

template<typename T1, typename T2>
void Delete_Map(map<T1, T2>& _map)
{
	for (const auto& pair : _map)
	{
		delete pair.second;
	}
	_map.clear();
}

template<typename T>
void SetD3DDebugName(T obj, const char* name)
{
	string decorated = "---------" + string(name) + "---------";
	obj->SetPrivateData(WKPDID_D3DDebugObjectName, (UINT)decorated.size(), decorated.c_str());
}

template<typename T>
void SetD3DDebugName(T obj, string name)
{
	string decorated = "---------" + name + "---------";
	obj->SetPrivateData(WKPDID_D3DDebugObjectName, (UINT)decorated.size(), decorated.c_str());
}

template<typename T>
void SetD3DDebugName(T obj, wstring name)
{
	string decorated = "---------" + GamePlayStatic::WStringToString(name) + "---------";
	obj->SetPrivateData(WKPDID_D3DDebugObjectName, (UINT)decorated.size(), decorated.c_str());
}