#pragma once

class CGameObject;
class CLevel;

namespace GamePlayStatic
{


	bool IsValid(CGameObject*& _GO); // GO의 유효성 검사 func
	void ChangeLevel(CLevel* _NextLevel, LEVEL_STATE _NextLevelState);
	void SpawnGameObject(CGameObject* _Target, int _LayerNum);
	void DestroyGameObject(CGameObject* _Target);

	void DrawDebugRect(const Matrix& _WorldMat, Vec3 _Color, bool _bDepthTest, float _LifeTime = 0.f);
	void DrawDebugRect(Vec3 _vWorldPos, Vec3 _vWorldScale, Vec3 _vWorldRot, Vec3 _Color, bool _bDepthTest, float _LifeTime = 0.f);
	void DrawDebugCircle(Vec3 _vWorldPos, float _fRadius, Vec3 _Color, bool _bDepthTest, float _LifeTime = 0.f);
	void DrawDebugCross(Vec3 _vWorldPos, float _fScale, Vec3 _Color, bool _bDepthTest, float _Duration = 0.f);

	string WStringToString(const wstring& wstr);

}

string ToString(const wstring& _str);
wstring ToWString(const string& _str);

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