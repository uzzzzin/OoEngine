#include "pch.h"
#include "global.h"

tTransformConstBuffer g_Transform = {};
tGlobalData g_GlobalData = {};

extern const char* COMPONENT_TYPE_STRING[(UINT)COMPONENT_TYPE::END]
=
{
	"TRANSFORM",

	"COLLIDER2D",
	"COLLIDER3D",

	"ANIMATOR2D",
	"ANIMATOR3D",

	"LIGHT2D",	
	"LIGHT3D",	

	"CAMERA",	
	"STATEMACHINE",
	"MOVEMENT",

	"MESHRENDER",
	"TILEMAP",
	"PARTICLESYSTEM",
	"SKYBOX",
	"DECAL",
	"LANDSCAPE",

};

extern const char* ASSET_TYPE_STRING[(UINT)ASSET_TYPE::END]
=
{
	"MESH",
	"MESHDATA",
	"TEXTURE",
	"MATERIAL",
	"SOUND",
	"COMPUTE_SHADER",
	"GRAPHICS_SHADER",
	"SHADER_DATA",
	"PREFAB",
	"FSM",
};