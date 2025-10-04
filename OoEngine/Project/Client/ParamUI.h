#pragma once

#include <Engine/CTexture.h>
#include "CImGuiMgr.h"
#include "EditorUI.h"

class ParamUI
{
private:
	static UINT		g_ParamUI_ID;

	static int		g_DescWidth;
	static int		g_nextItemWidth;

	static EditorUI*			g_Inst;
	static UI_DELEGATE_PARAM1	g_Delegate;

public:
	static void ResetParamUIID() { g_ParamUI_ID = 0; }

	// desc ≈∏¿Ã∆≤ width, nextItemWidth
	static void SetDescWidth(int _DescWidth, int _nextItemWidth = 150) 
	{
		g_DescWidth = _DescWidth; 
		g_nextItemWidth = _nextItemWidth;
	}

	static void RegisterTextureDelegate(EditorUI* _Inst, UI_DELEGATE_PARAM1 _Delegate)
	{
		g_Inst = _Inst;
		g_Delegate = _Delegate;
	}

public:
	static int Param_Text(const string& _strName, string& _pInOut, bool _OnTitle = true, string _hint = "");
	static int Param_DragInt(const string& _strName, int* _pInOut, bool _OnTitle = true, int _Speed = 1);
	static int Param_DragFloat(const string& _strName, float* _pInOut, bool _OnTitle = true, float _Speed = 1.f);
	static int Param_DragVec2(const string& _strName, Vec2* _pInOut, bool _OnTitle = true, float _Speed = 1.f);
	static int Param_DragVec3(const string& _strName, Vec3* _pInOut, bool _OnTitle = true, float _Speed = 1.f);
	static int Param_DragVec4(const string& _strName, Vec4* _pInOut, bool _OnTitle = true, float _Speed = 1.f);
	static int Param_DragMat(const string& _strName, Matrix* _pInOut, bool _OnTitle = true, float _Speed = 1.f);

	static int Param_Tex(const string& _strName, Ptr<CTexture>& _Tex, bool _OnTitle = true);
};

