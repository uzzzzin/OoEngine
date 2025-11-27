#pragma once

#include <stdlib.h>
#include <Windows.h>
#include <typeinfo>
#include <memory>

#include <string>
#include <array>
#include <vector>
#include <list>
#include <map>
#include <algorithm>
#include <variant>
<<<<<<< HEAD
#include <shobjidl.h>    // IFileOpenDialog
=======
#include <shobjidl.h>   // IFileOpenDialog
#include <wincodec.h>	// for Image Encoding 
>>>>>>> develop

using std::vector;
using std::list;
using std::map;
using std::make_pair;
using std::wstring;
using std::string;

// FileSystem
#include <filesystem>
using namespace std::filesystem;

#include <wrl.h>
using namespace Microsoft::WRL;
using std::shared_ptr;

// DirectX 헤더, 라이브러리
#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <dxgidebug.h>   // DXGI 디버그 인터페이스
#include <dxgi1_3.h>	// DXGI 1.3 헤더 추가

using namespace DirectX;
#pragma comment(lib, "d3d11")
#pragma comment(lib, "d3dcompiler")

#pragma comment(lib, "dxguid.lib")  // DXGI 디버그 인터페이스
#pragma comment(lib, "dxgi.lib")    // DXGI 라이브러리

// DirectXTex
#include <DirectXTex.h>

// SimpleMath
#include <SimpleMath.h>
using namespace DirectX::SimpleMath;

typedef Vector2 Vec2;
typedef Vector3 Vec3;
typedef Vector4 Vec4;

// Engine 헤더
#include "singleton.h"
#include "enum.h"
#include "define.h"
#include "struct.h"
#include "Ptr.h"
#include "func.h"