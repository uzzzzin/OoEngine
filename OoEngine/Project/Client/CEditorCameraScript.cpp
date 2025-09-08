#include "pch.h"
#include "CEditorCameraScript.h"

CEditorCameraScript::CEditorCameraScript()
	: CScript(-1)
	, m_CamSpeed(500.f)
{
}

CEditorCameraScript::~CEditorCameraScript()
{
}

void CEditorCameraScript::tick()
{
	if (KEY_TAP(KEY::P)) // 카메라 투영 타입 변경
	{
		if (Camera()->GetProjType() == PROJ_TYPE::ORTHOGRAPHIC)
			Camera()->SetProjType(PROJ_TYPE::PERSPECTIVE);
		else
		{
			Camera()->SetProjType(PROJ_TYPE::ORTHOGRAPHIC);

			Vec3 pos = Transform()->GetRelativePos();
			Transform()->SetRelativePos(Vec3(pos.x, pos.y, 0.f)); // Z축은 정면을 바라볼 수 있도록 함.
			Transform()->SetRelativeRotation(Vec3(0.f, 0.f, 0.f)); // 회전 상태 초기화
		}
	}

	if (Camera()->GetProjType() == PROJ_TYPE::ORTHOGRAPHIC)
	{
		MoveOrthographic();
	}
	else
	{
		MovePerspective();
	}

	//카메라 시야 배율 혹은 각 조정
	if (KEY_PRESSED(KEY::NUM1)) // 줌 인
	{
		float scale = Camera()->GetScale();
		if (Camera()->GetProjType() == PROJ_TYPE::ORTHOGRAPHIC)
		{
			scale = Camera()->GetScale() - ENGINE_DT * 0.2f;
			if (scale <= 0.001)
				scale = 0.001;
			Camera()->SetScale(scale);
		}
		else
			Camera()->SetFOV(Camera()->GetFOV() - ENGINE_DT * 2.f);
	}

	if (KEY_PRESSED(KEY::NUM2)) // 줌 아웃
	{
		if (Camera()->GetProjType() == PROJ_TYPE::ORTHOGRAPHIC)
			Camera()->SetScale(Camera()->GetScale() + ENGINE_DT * 0.2f);
		else
			Camera()->SetFOV(Camera()->GetFOV() + ENGINE_DT * 2.f);
	}
}

void CEditorCameraScript::MoveOrthographic()
{
	Vec3 vPos = Transform()->GetRelativePos();

	if (KEY_PRESSED(KEY::W))
	{
		vPos.y += ENGINE_DT * m_CamSpeed;
	}

	if (KEY_PRESSED(KEY::S))
	{
		vPos.y -= ENGINE_DT * m_CamSpeed;
	}

	if (KEY_PRESSED(KEY::A))
	{
		vPos.x -= ENGINE_DT * m_CamSpeed;
	}

	if (KEY_PRESSED(KEY::D))
	{
		vPos.x += ENGINE_DT * m_CamSpeed;
	}

	Transform()->SetRelativePos(vPos);
}

void CEditorCameraScript::MovePerspective()
{
	Vec3 vPos = Transform()->GetRelativePos();

	Vec3 vFront = Transform()->GetWorldDir(DIR_TYPE::FRONT);
	Vec3 vRight = Transform()->GetWorldDir(DIR_TYPE::RIGHT);

	if (KEY_PRESSED(KEY::W)) // 앞으로
	{
		vPos += ENGINE_DT * m_CamSpeed * vFront;
	}

	if (KEY_PRESSED(KEY::S))
	{
		vPos += ENGINE_DT * m_CamSpeed * -vFront;
	}

	if (KEY_PRESSED(KEY::A))
	{
		vPos += ENGINE_DT * m_CamSpeed * -vRight;
	}

	if (KEY_PRESSED(KEY::D))
	{
		vPos += ENGINE_DT * m_CamSpeed * vRight;
	}

	Transform()->SetRelativePos(vPos);

	if (KEY_PRESSED(KEY::RBTN))
	{
		Vec2 vDrag = CKeyMgr::GetInst()->GetMouseDrag();
		Vec3 vRot = Transform()->GetRelativeRotation();
		vRot.y += vDrag.x * ENGINE_DT * XM_PI * 2.f;
		vRot.x += vDrag.y * ENGINE_DT * XM_PI * 2.f;
		Transform()->SetRelativeRotation(vRot);
	}
}