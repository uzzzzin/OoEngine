# OoEngine

C++17과 DirectX 11로 만든 Windows용 2D 게임 엔진입니다.<br>
ImGui 기반 에디터에서 레벨을 편집하고 바로 실행해 볼 수 있습니다.

[Features](#features) · [빌드와 실행](#빌드와-실행) · [에디터 둘러보기](#에디터-둘러보기) · [첫 오브젝트 만들기](#첫-오브젝트-만들기) · [기능별 사용법](#기능별-사용법) · [스크립트와 State](#스크립트와-state) · [프로젝트 구조](#프로젝트-구조) · [문제 해결](#문제-해결)

처음 사용한다면 [빌드와 실행](#빌드와-실행)을 마친 뒤 [첫 오브젝트 만들기](#첫-오브젝트-만들기)를 따라 해 보세요.

## Features

### Engine

| 분야 | 기능 |
| --- | --- |
| **Core** | GameObject–Component 구조, Level당 Layer 32개 |
| **Rendering** | Opaque, Masked, Transparent, Post Process 순서로 렌더링 |
| **2D** | Sprite Animation, TileMap, 2D Light |
| **Particle** | Compute Shader 기반 GPU Particle |
| **Physics** | 2D Collision, Layer별 충돌 설정 |
| **AI** | FSM, Blackboard로 데이터 공유 |
| **Audio** | FMOD 사운드 재생 |
| **Save / Load** | Level, Prefab, Material, FSM, Shader 설정 |

### Editor

| 분야 | 기능 |
| --- | --- |
| **UI** | ImGui Docking으로 창 배치 변경 |
| **Tool** | TileMap Editor, Anim2D Editor, Atlas Maker, Graphics Shader Editor |
| **Play** | 에디터에서 바로 Play, Pause, Stop |
| **Asset** | 파일이 바뀌면 목록 자동 갱신 |

## 빌드와 실행

처음이라면 1번부터 4번까지 순서대로 따라 하세요. 한 번 설정해 두면 다음부터는 4번의 실행만 하면 됩니다.

### 필요한 것

| 항목 | 버전 | 용도 |
| --- | --- | --- |
| Visual Studio 2022 | `C++를 사용한 데스크톱 개발` 워크로드, MSVC v143 | 빌드와 실행 |
| Windows SDK | 10.0.22621.0 | DirectX 11 |
| [vcpkg](https://github.com/microsoft/vcpkg) | 최신 버전 | `directxtk`, `directxtex` 설치 |
| [FMOD Engine](https://www.fmod.com/download) | 2.02.30에서 개발 | 사운드 재생 |

Visual Studio 워크로드와 Windows SDK는 Visual Studio Installer에서 함께 설치할 수 있습니다.<br>
Dear ImGui 1.92.0은 저장소에 들어 있어 따로 받지 않아도 됩니다.

### 1. 저장소와 라이브러리 받기

PowerShell을 열고 저장소를 받습니다.

```powershell
git clone https://github.com/uzzzzin/OoEngine.git
```

vcpkg를 설치한 폴더로 이동해 라이브러리를 설치합니다. 시간이 조금 걸릴 수 있습니다.

```powershell
.\vcpkg install directxtk:x64-windows directxtex:x64-windows
```

### 2. vcpkg 경로 바꾸기

프로젝트 파일에는 개발자 PC의 vcpkg 경로가 적혀 있어, 자신의 경로로 바꿔야 합니다.

1. `OoEngine/Project/`에서 아래 네 파일을 메모장이나 VS Code로 엽니다.
   - `Client/Client.vcxproj`
   - `Engine/Engine.vcxproj`
   - `Scripts/Scripts.vcxproj`
   - `States/States.vcxproj`
2. `vcpkg\installed`를 검색합니다.
3. 바로 앞에 적힌 폴더 경로를 vcpkg를 설치한 경로로 모두 바꾸고 저장합니다.

### 3. FMOD 파일 복사

FMOD는 재배포할 수 없어 저장소에 없습니다. FMOD Engine을 설치한 뒤, 설치 폴더의 `api/core`에서 아래 파일을 복사하세요. `.lib`와 `.dll`은 **x64** 폴더에 있는 것을 사용합니다.

| 복사할 파일 | 붙여 넣을 위치 |
| --- | --- |
| `inc` 폴더 안의 파일 전체 | `OoEngine/External/Include/FMOD/` |
| `fmod_vc.lib`, `fmodL_vc.lib` | `OoEngine/External/Library/FMOD/` |
| `fmod.dll`, `fmodL.dll` | `OoEngine/OutputFile/bin/` |

붙여 넣을 폴더가 없으면 새로 만드세요.

### 4. 빌드하고 실행하기

1. `OoEngine/OoEngine.sln`을 Visual Studio로 엽니다.
2. 위쪽 도구 모음에서 `Debug`와 `x64`를 선택합니다.
3. 솔루션 탐색기에서 `CodeGen`을 오른쪽 클릭해 `빌드`를 누르고, `CodeGen_State`도 똑같이 빌드합니다. 처음 한 번만 하면 됩니다.
4. `빌드 > 솔루션 빌드`를 누릅니다.
5. `Client`를 오른쪽 클릭해 `시작 프로젝트로 설정`을 누릅니다.
6. `F5`를 누르면 에디터가 열립니다.

빌드가 안 되면 [문제 해결](#문제-해결)을 확인하세요.

> [!NOTE]
> Release로 빌드할 때도 `CodeGen_State`는 **Debug로 한 번** 먼저 빌드해야 합니다.

## 에디터 둘러보기

에디터를 켜면 여러 기능을 미리 넣어 둔 샘플 레벨이 열립니다. 저장한 레벨은 자동으로 열리지 않으니 `Level > Load Level`로 불러오세요.

### 화면 구성

| 창 | 하는 일 |
| --- | --- |
| **메뉴 바** (맨 위) | 오브젝트와 에셋 만들기, 레벨 저장, 편집 도구 열기 |
| **STOP / PLAY / PAUSE** (메뉴 바 가운데) | 게임 실행, 일시 정지, 종료 |
| **Outliner** | 지금 레벨에 있는 오브젝트 목록 |
| **Content** | 텍스처, 사운드, 프리팹 등 사용할 수 있는 에셋 목록 |
| **Inspector** | 선택한 오브젝트나 에셋의 설정값 |

창은 제목 부분을 드래그해 원하는 자리에 붙일 수 있습니다.<br>
처음에 함께 열리는 `Graphics Shader Editor`는 셰이더를 만들 때만 쓰므로 닫아도 됩니다.

### 화면 움직이기

| 키 | 동작 |
| --- | --- |
| `A` / `D` | 카메라를 왼쪽 / 오른쪽으로 이동 |
| `W` / `S` | 원근 투영: 앞 / 뒤로 이동<br>직교 투영: 위 / 아래로 이동 |
| 마우스 오른쪽 드래그 | 카메라 회전 (원근 투영에서만) |
| 숫자 패드 `1` / `2` | 줌 인 / 줌 아웃 |
| `P` | 원근 투영과 직교 투영 전환 |
| `O` | 충돌 영역 등 디버그 표시 켜기 / 끄기 |

처음에는 원근 투영입니다. 2D 화면을 정면에서 보려면 `P`를 눌러 직교 투영으로 바꾸세요.<br>
물체가 어디 있는지 모르겠다면 Outliner에서 이름을 클릭하세요. 카메라가 그 위치로 이동합니다.

## 첫 오브젝트 만들기

이미지 하나를 화면에 띄우고, 움직이게 한 다음 저장해 봅니다. 샘플 레벨에서 그대로 따라 하면 됩니다.

### 1. 빈 오브젝트 만들기

1. `GameObject > GameObject 생성`을 누릅니다.
2. Outliner에 `Empty GameObject`가 생깁니다. 오른쪽 클릭하고 `이름 재설정`에 이름을 입력한 뒤 `재설정`을 누릅니다.
3. 이름을 왼쪽 클릭해 선택합니다. Inspector에 `Transform`이 보이면 됩니다.

아직 그리는 기능이 없으므로 화면에는 아무것도 보이지 않습니다.

### 2. 화면에 보이게 하기

1. 오브젝트를 선택한 채 `GameObject > Component > MESHRENDER > 추가`를 누릅니다.
2. Inspector의 `MeshRender`에서 `Mesh` 오른쪽의 작은 버튼을 누르고 `RectMesh`를 더블클릭합니다.
3. 같은 방법으로 `Material`에서 `Std2DMtrl`을 더블클릭합니다.
4. `Transform`의 값을 아래처럼 바꿉니다. 숫자 칸은 좌우로 드래그하거나, 더블클릭해서 직접 입력할 수 있습니다.

| 항목 | X | Y | Z |
| --- | --- | --- | --- |
| **Position** | `-200` | `200` | `500` |
| **Scale** | `100` | `100` | `1` |

화면에 사각형이 나타나면 성공입니다. 아직 이미지를 고르지 않아 분홍색이나 샘플 그림으로 보일 수 있습니다.

> [!IMPORTANT]
> `Mesh`와 `Material`을 모두 정한 다음 `PLAY`를 누르세요. 비어 있으면 에디터가 오류로 멈출 수 있습니다.

### 3. 원하는 이미지 넣기

1. 이미지 파일을 `OoEngine/OutputFile/content/texture/`에 복사합니다. Content 창의 `TEXTURE`에 자동으로 나타납니다.
2. 오브젝트를 선택하고 `MeshRender`의 `Dynamic Material 기본값 세팅창 열기`를 누릅니다.
3. `TEXTURE PARAMETER`를 펼칩니다.
4. 맨 위 `TEX_0`의 작은 버튼을 누르고, 목록에서 이미지를 더블클릭합니다.
5. 창을 닫습니다. 사각형이 고른 이미지로 바뀝니다.

이미지가 찌그러져 보이면 `Scale`의 X와 Y를 이미지의 가로세로 비율에 맞추세요.

### 4. 움직여 보기

1. 오브젝트를 선택하고 `GameObject > Script > CMissileScript > 추가`를 누릅니다.
2. `PLAY`를 누릅니다. 오브젝트가 위로 날아가다가 약 1초 뒤 사라집니다.
3. `STOP`을 누르면 실행하기 전 상태로 돌아옵니다.

`CMissileScript`는 미사일용 예제라서 실행 중에는 이미지가 물방울로 바뀝니다.<br>
샘플 레벨의 `Player`도 움직여 볼 수 있습니다. `PLAY` 중에 방향키로 이동하고 `Space`로 미사일을 발사합니다.

> [!TIP]
> `PLAY` 중에 바꾼 값은 `STOP`을 누르면 사라집니다. 남기고 싶은 값은 `STOP` 상태에서 바꾸세요.

### 5. 레벨 저장하기

1. `STOP` 상태인지 확인합니다.
2. `Level > Save Level`을 누릅니다.
3. 파일 이름을 `.lv`까지 입력하고 저장합니다. 예: `my_level.lv`

다음에 에디터를 켰을 때 `Level > Load Level`에서 이 파일을 열면 이어서 작업할 수 있습니다.

> [!WARNING]
> `temp.lv`는 `PLAY`를 누를 때마다 덮어쓰는 임시 파일입니다. 레벨은 꼭 다른 이름으로 저장하세요.

## 기능별 사용법

### 오브젝트 관리하기

| 하고 싶은 일 | 방법 |
| --- | --- |
| 이름 바꾸기 | Outliner에서 오른쪽 클릭 > `이름 재설정` |
| 삭제하기 | Outliner에서 오른쪽 클릭 > `삭제` > `이 버튼 누르면 진짜 삭제` |
| 다른 오브젝트의 자식으로 넣기 | Outliner에서 부모로 삼을 오브젝트 위로 드래그 |
| 자식에서 빼기 | Outliner의 빈 곳으로 드래그 |
| 프리팹으로 저장하기 | Outliner에서 오른쪽 클릭 > `프리팹 생성` |

부모를 움직이면 자식도 함께 움직입니다.<br>
프리팹은 `content/prefab/`에 저장되며, 지금은 스크립트에서 불러와 사용합니다.

### 컴포넌트 고르기

오브젝트를 선택하고 `GameObject > Component`에서 필요한 기능을 추가합니다.

| 컴포넌트 | 언제 쓰나요? |
| --- | --- |
| `MESHRENDER` | 이미지를 화면에 그릴 때 |
| `ANIMATOR2D` | 이미지를 애니메이션으로 움직일 때. `MESHRENDER`도 필요합니다. |
| `COLLIDER2D` | 다른 물체와 부딪히는지 알아낼 때 |
| `MOVEMENT` | 속도, 중력, 마찰로 움직일 때 |
| `LIGHT2D` | 주변을 밝힐 때 |
| `CAMERA` | 게임 화면을 비출 때 |
| `TILEMAP` | 타일로 맵을 만들 때 |
| `PARTICLESYSTEM` | 연기나 불꽃 같은 효과를 낼 때 |
| `STATEMACHINE` | 대기, 공격 같은 상태에 따라 행동을 바꿀 때 |

> [!WARNING]
> - 같은 컴포넌트를 두 번 추가하지 마세요.
> - `MESHRENDER`, `TILEMAP`, `PARTICLESYSTEM`은 한 오브젝트에 **하나만** 넣으세요.
>
> 지키지 않으면 에디터가 오류로 멈출 수 있습니다. 목록에 있는 3D 컴포넌트와 `SKYBOX`, `DECAL`, `LANDSCAPE`는 아직 동작하지 않습니다.

### 조명 넣기

`Std2DMtrl`을 쓰는 이미지는 조명이 없으면 검게 보입니다. 샘플 레벨에는 `Light1`이 이미 들어 있습니다.

1. 새 오브젝트에 `LIGHT2D`를 추가합니다.
2. Inspector에서 `Light Type`을 고릅니다.
   - `Directional Light`: 레벨 전체를 밝힙니다.
   - `Point Light`: 한 점을 중심으로 주변을 밝힙니다.
   - `Spot Light`: 한 방향을 부채꼴로 밝힙니다.
3. `Light Color`와 `Light Ambient`로 색과 밝기를 정합니다. 화면 전체를 원래 색으로 보려면 `Directional Light`의 `Light Ambient`를 흰색으로 바꾸세요.
4. `Point Light`와 `Spot Light`는 `Range`로 빛이 닿는 거리를 정합니다.

### 충돌 설정하기

1. 부딪힐 두 오브젝트에 `COLLIDER2D`를 추가합니다.
2. Inspector 맨 위의 `Layer`에서 각 오브젝트의 레이어를 고릅니다.
3. `Layer > Layer간 충돌 관리`를 열고, 두 레이어가 만나는 칸을 체크합니다. 칸에 마우스를 올리면 레이어 이름이 보입니다.
4. `O`를 눌러 충돌 영역을 확인하고, `Offset Position`과 `Offset Scale`로 위치와 크기를 맞춥니다.

부딪혔을 때 일어날 일은 스크립트에서 정합니다.

### 레이어 관리하기

`Layer` 메뉴에는 0번부터 31번까지 레이어가 있습니다.

- **이름 바꾸기:** 레이어를 오른쪽 클릭하고 이름을 입력한 뒤 `OK`를 누릅니다.
- **보이기 / 숨기기:** 레이어를 왼쪽 클릭합니다.
- **한꺼번에 바꾸기:** `Layer All Active`는 모두 보이기, `Layer All DeActive`는 모두 숨기기입니다.

보이기와 숨기기는 편집 화면에만 적용됩니다. `PLAY` 화면에서 보일 레이어는 `CAMERA` 컴포넌트에서 정합니다.<br>
바꾼 이름을 유지하려면 레벨을 저장하세요.

### 타일맵 만들기

타일 여러 개가 그려진 이미지 한 장(아틀라스)에서 타일을 골라 맵에 칠합니다. 예제 이미지 `tile.bmp`로 연습해 보세요.

**준비하기**

1. 새 오브젝트에 `TILEMAP`을 추가하고, `Position`의 Z를 `500`으로 바꿉니다.
2. Inspector에서 `TileMap Editor Open`을 누릅니다.
3. `TileMapDetail` 창에서 아래 값을 정합니다.

| 항목 | 뜻 | 연습용 값 |
| --- | --- | --- |
| `Tile Grid` | 맵의 가로, 세로 칸 수 | `10`, `5` |
| `Tile Size` | 맵에 보이는 한 칸의 크기 | `64`, `64` |
| `Key` | 사용할 이미지. 작은 버튼을 누르고 목록에서 더블클릭합니다. | `texture\tile.bmp` |
| `Atlas Grid Size` | 이미지 안에서 타일 한 칸의 픽셀 크기 | `64`, `64` |

**칠하기**

1. `AtlasView` 창에서 사용할 타일을 더블클릭합니다.
2. `TileView` 창에서 칠할 칸을 더블클릭합니다.
3. 다 칠했으면 레벨을 저장합니다.

창을 클릭한 뒤 왼쪽 `Ctrl`을 누른 채 휠을 굴리면 이미지가 확대되거나 축소됩니다.<br>
창을 닫았다면 TileMap Editor의 `View` 메뉴에서 다시 열 수 있습니다.

> [!WARNING]
> `Tile Grid`를 바꾸면 칠한 내용이 모두 지워집니다. 맵 크기를 먼저 정하고 칠하세요.

### 애니메이션 만들기

동작이 칸칸이 그려진 이미지에서 칸을 순서대로 골라 애니메이션을 만듭니다. 예제 이미지 `link.png`는 가로 10칸, 세로 8칸입니다.

1. `MESHRENDER`를 설정한 오브젝트에 `ANIMATOR2D`를 추가합니다.
2. Inspector에서 `새 Anim 추가 ( Open AnimEditor )`를 누릅니다.
3. `AtlasBrowser` 창에서 `Atlas Texture 선택`을 누르고 `content/texture/`의 이미지를 엽니다.
4. `아틀라스 그리드 개수`에 가로, 세로 칸 수를 입력하고 `Grid 세팅`을 누릅니다.
5. 재생할 순서대로 칸을 더블클릭합니다. 잘못 골랐다면 `Grid, Anim 선택 초기화`를 누르고 4번부터 다시 합니다.
6. `Timeline` 창에서 프레임마다 시간(`Duration`, 초)과 위치(`Offset`)를 조절합니다. 시간의 기본값은 0.1초입니다.
7. `Preview` 창에서 `▶`를 눌러 확인합니다. `Repeat`를 켜면 반복 재생됩니다.
8. `Anim Key`에 이름을 입력하고 `Anim 추가`를 누릅니다.

Inspector의 `보유 Anim List`에 이름이 나타나면 성공입니다.

- **수정하기:** 목록에서 이름을 클릭하고 `Anim 편집`을 누릅니다. 고친 뒤 `Anim 추가`를 누르면 저장됩니다.
- **삭제하기:** 목록에서 이름을 클릭하고 `Anim 삭제`를 누릅니다.

> [!NOTE]
> - 만든 애니메이션은 자동으로 재생되지 않습니다. 스크립트에서 `Anim Key`로 재생하세요.
> - 이미 있는 `Anim Key`로 새로 만들거나, 편집하면서 `Anim Key`를 바꾸면 에디터가 멈출 수 있습니다.

### 이미지 여러 장을 한 장으로 합치기

Atlas Maker는 낱장 이미지를 타일맵과 애니메이션에 쓸 아틀라스로 만들어 줍니다.

1. 합칠 이미지를 `content/texture/`에 넣습니다.
2. `Editor > Atlas Maker`를 엽니다.
3. `가로에 배치되는 텍스쳐 개수`를 입력합니다.
4. `저장될 파일명`을 확장자까지 입력합니다. 예: `my_atlas.png`. 이미 있는 이름은 쓸 수 없습니다.
5. `Atlas source 선택`을 누르고 이미지를 모두 고릅니다. `Ctrl`을 누른 채 클릭하면 여러 장을 고를 수 있습니다.
6. 결과를 확인하고 `Atlas Texture 저장`을 누릅니다.

한 칸의 크기는 가장 큰 이미지에 맞춰집니다. 완성된 파일은 `content/texture/`에 저장됩니다.

### 머티리얼 만들기

여러 오브젝트가 같은 셰이더와 텍스처를 쓸 때 만들어 두면 편합니다.

1. `Asset > Material 생성`에 이름을 입력하고 `Create`를 누릅니다. 새 머티리얼이 Inspector에 열립니다.
2. Content 창의 `GRAPHICS_SHADER`에서 셰이더를 `Shader Name` 칸으로 드래그합니다. 기본 2D 셰이더는 `Std2DShader`입니다.
3. 텍스처와 값을 정하고 `Material Save`를 누릅니다.
4. 오브젝트를 선택하고, Content 창의 `MATERIAL`에서 만든 머티리얼을 `MeshRender`의 `Material` 칸으로 드래그합니다.

### 셰이더 만들기

셰이더(HLSL)를 직접 작성할 줄 아는 사람을 위한 기능입니다.

1. `Asset > Graphics Shader Editor 열기`를 누릅니다.
2. 새로 만들려면 `Click New Graphics Shader!`를 누릅니다. 기존 셰이더를 고치려면 Content 창의 `GRAPHICS_SHADER`에서 드래그해 넣습니다.
3. 이름(`Key`)과 사용할 셰이더 파일을 정합니다.
4. Rasterizer, Depth Stencil, Blend, Domain을 고릅니다.
5. 새로 만들 때는 `Create & Save`, 고칠 때는 `Recompile & Save`를 누릅니다.

## 스크립트와 State

### 스크립트 추가하기

스크립트는 오브젝트의 동작을 직접 만드는 기능입니다. 코드는 Visual Studio에서 작성하고, 연결은 에디터에서 합니다.

**Visual Studio에서**

1. 에디터를 종료합니다.
2. 솔루션 탐색기에서 `Scripts` 프로젝트에 새 클래스를 추가합니다. 처음이라면 비어 있는 예제 `CNewScript`를 참고하세요.
3. 이름은 `C`로 시작하고, 파일 이름은 클래스 이름과 똑같이 짓습니다. 예: `CEnemyScript`
4. 동작을 작성하고 `Client`를 다시 실행합니다. 빌드할 때 에디터에 자동으로 등록됩니다.

**에디터에서**

1. Outliner에서 오브젝트를 선택합니다.
2. `GameObject > Script`에서 만든 스크립트를 찾아 `추가`를 누릅니다.
3. `PLAY`를 눌러 확인합니다. 스크립트는 `PLAY` 중에만 동작합니다.
4. 잘 동작하면 `STOP`을 누르고 레벨을 저장합니다.

함께 들어 있는 예제 스크립트는 다음과 같습니다.

| 스크립트 | 하는 일 | 필요한 컴포넌트 |
| --- | --- | --- |
| `CMissileScript` | 위로 날아가다가 약 1초 뒤 사라짐 | `MESHRENDER` |
| `CCameraMoveScript` | 키보드로 게임 카메라 이동 | `CAMERA` |
| `CPlayerScript` | 방향키 이동, `Space`로 미사일 발사 | `MESHRENDER`, `COLLIDER2D`, `ANIMATOR2D`, `STATEMACHINE`, `MOVEMENT` |
| `CNewScript` | 아무 동작도 하지 않는 빈 예제 | 없음 |

> [!IMPORTANT]
> 필요한 컴포넌트가 없는 오브젝트에 스크립트를 넣고 `PLAY`를 누르면 에디터가 멈출 수 있습니다.

### State 추가하기

State는 `대기`, `추적`, `공격`처럼 캐릭터의 상태 하나를 뜻합니다. 여러 State를 묶은 것이 **FSM**이고, 오브젝트는 StateMachine 컴포넌트로 FSM을 사용합니다.

**1. State 만들기**

Visual Studio의 `States` 프로젝트에 클래스를 추가합니다. 방법과 이름 규칙은 스크립트와 같습니다.

**2. FSM에 담기**

1. 에디터에서 `Asset > FSM 생성`에 이름을 입력하고 `Create`를 누릅니다. 새 FSM이 Inspector에 열립니다.
2. 이 State를 부를 이름(State Key)을 입력합니다. 예: `Idle`
3. `STATE 추가`를 누르고, 목록에서 연결할 State를 더블클릭합니다.
4. 필요한 State를 모두 추가한 뒤 `FSM 저장`을 누릅니다.

**3. 오브젝트에 연결하기**

1. 오브젝트를 선택하고 `STATEMACHINE` 컴포넌트를 추가합니다.
2. Content 창의 `FSM`에서 만든 FSM을 Inspector의 `FSM` 칸으로 드래그합니다.
3. `PLAY`를 누르고 Inspector의 `현재 State`에서 지금 상태를 확인합니다.

> [!NOTE]
> 시작 State는 자동으로 정해지지 않습니다. 오브젝트의 스크립트에서 처음 사용할 State로 전환하세요.

## 프로젝트 구조

```text
OoEngine/
├─ Project/
│  ├─ Engine/          엔진 코어, 셰이더
│  ├─ Client/          실행 파일, 에디터
│  ├─ Scripts/         게임 스크립트
│  ├─ States/          FSM State
│  ├─ CodeGen/         스크립트 자동 등록
│  └─ CodeGen_State/   State 자동 등록
├─ External/           헤더, 라이브러리
└─ OutputFile/
   ├─ bin/             실행 파일
   └─ content/         레벨, 텍스처 등 에셋
```

> [!IMPORTANT]
> 엔진 헤더와 셰이더는 `Project/`에서 수정하세요. `External/Include/`와 `content/shader/`에 있는 것은 빌드할 때 복사되는 파일입니다.

## 문제 해결

### 빌드할 때

| 증상 | 해결 방법 |
| --- | --- |
| `FMOD/fmod.h`를 열 수 없음 | [FMOD 헤더 복사](#3-fmod-파일-복사) |
| `DirectXTex.h`를 열 수 없음 | [vcpkg 경로 확인](#2-vcpkg-경로-바꾸기) |
| `CodeGen.exe`, `CodeGen_State.exe`를 찾을 수 없음 | 두 프로젝트를 Debug로 먼저 빌드 |
| `fmod.dll`, `fmodL.dll`이 없음 | DLL을 `OutputFile/bin/`에 복사 |
| 에셋이나 폰트를 불러오지 못함 | `Client` 속성의 `디버깅 > 작업 디렉터리`를 `OutputFile/bin`으로 설정 |

### 에디터를 쓸 때

| 증상 | 확인할 것 |
| --- | --- |
| 컴포넌트나 스크립트 메뉴가 회색임 | Outliner에서 오브젝트를 먼저 선택했나요? |
| 오브젝트가 안 보임 | `Mesh`와 `Material`을 정했나요? `Scale`이 너무 작거나 `Position`의 Z가 `0`은 아닌가요? |
| 분홍색 사각형으로 보임 | [텍스처](#3-원하는-이미지-넣기)를 골랐나요? |
| 이미지가 검게 보임 | 레벨에 [조명](#조명-넣기)이 있나요? |
| 이미지가 목록에 없음 | 파일이 `content/texture/` 안에 있나요? |
| `PLAY`에서는 안 보임 | 레벨에 `CAMERA`가 있고, 그 카메라가 오브젝트의 레이어를 비추나요? |
| 스크립트가 동작하지 않음 | `PLAY` 상태인가요? |
| 바꾼 값이 사라짐 | `PLAY` 중에 바꾸지 않았나요? 레벨을 저장했나요? |
| 컴포넌트를 잘못 추가함 | 오브젝트를 삭제하고 새로 만드는 것이 가장 안전합니다. |
