#include "pch.h"
#include "MovementUI.h"

#include <Engine/CMovement.h>

MovementUI::MovementUI()
	: ComponentUI("Movement", "##MovementUI", COMPONENT_TYPE::MOVEMENT)
	, startOffset(160)
	, nextItemWidth(200)
{
}

MovementUI::~MovementUI()
{
}

void MovementUI::render_tick()
{
	CMovement* pMovement = GetTarget()->Movement();

	// Force
	ImGui::Text("Force");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);
	Vec3 force = pMovement->GetForce();
	ImGui::DragFloat3("##MovementForce", force, 0, ImGuiInputTextFlags_ReadOnly);

	// Accel
	ImGui::Text("Accel");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);
	Vec3 accel = pMovement->GetAccel();
	ImGui::DragFloat3("##MovementAccel", accel, 0, ImGuiInputTextFlags_ReadOnly);

	// Accel
	ImGui::Text("Velocity");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);
	Vec3 velocity = pMovement->GetVelocity();
	//ImGui::DragFloat3("##MovementVelocity", velocity, 0, ImGuiInputTextFlags_ReadOnly);
	ImGui::DragFloat3("##MovementVelocity", velocity);


	// Mass
	ImGui::Text("Mass");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);
	float mass = pMovement->GetMass();
	ImGui::DragFloat("##MovementMass", &mass);
	pMovement->SetMass(mass);

	ImGui::Separator(); // ---------------------------------------------------------------------

	// Use Gravity
	ImGui::Text("Use Gravity");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);
	bool useGravity = pMovement->IsUseGravity();
	ImGui::Checkbox("##MovementUseGravity", &useGravity);
	pMovement->SetUseGravity(useGravity);

	ImGui::BeginDisabled(!useGravity);
	{
		// Gravity Direction
		ImGui::Text("Gravity Direction");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(nextItemWidth);
		Vec3 gravityDir = pMovement->GetGravityDir();
		ImGui::DragFloat3("##MovementGravityDir", gravityDir);
		pMovement->SetGravityDir(gravityDir);

		// Gravity Accel
		ImGui::Text("Gravity Accel");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(nextItemWidth);
		float gravityAccel = pMovement->GetGravityAccel();
		ImGui::DragFloat("##MovementGravityAccel", &gravityAccel);
		pMovement->SetGravityAccel(gravityAccel);

		// Final Gravity Accelation
		ImGui::Text("Gravity Accelation");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(nextItemWidth);
		Vec3 gravityAccelation = (gravityDir * gravityAccel);
		ImGui::DragFloat3("##MovementGravityAccelation", gravityAccelation, 0, ImGuiInputTextFlags_ReadOnly);
	}
	ImGui::EndDisabled();

	ImGui::Separator(); // ---------------------------------------------------------------------

	// Init Speed
	ImGui::Text("Init Speed");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);
	float initSpeed = pMovement->GetInitSpeed();
	ImGui::DragFloat("##MovementInitSpeed", &initSpeed);
	pMovement->SetInitSpeed(initSpeed);

	// On Ground
	ImGui::Text("On Ground");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);
	bool onGround = pMovement->IsGround();
	ImGui::Checkbox("##MovementOnGround", &onGround);
	pMovement->SetGround(onGround);

	ImGui::BeginDisabled(!onGround);
	{
		// On Ground Max Speed
		ImGui::Text("OnGround Max Speed");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(nextItemWidth);
		float maxSpeed_OnGround = pMovement->GetMaxSpeed_Ground();
		ImGui::DragFloat("##MovementMaxSpeedOnGround", &maxSpeed_OnGround);
		pMovement->SetMaxSpeed_Ground(maxSpeed_OnGround);

	}
	ImGui::EndDisabled();

	ImGui::BeginDisabled(onGround);
	{
		// In Air Max Speed
		ImGui::Text("InAir Max Speed");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(nextItemWidth);
		float maxSpeed_InAir = pMovement->GetMaxSpeed_InAir();
		ImGui::DragFloat("##MovementMaxSpeedInAir", &maxSpeed_InAir);
		pMovement->SetMaxSpeed_InAir(maxSpeed_InAir);
	}
	ImGui::EndDisabled();

	ImGui::Separator(); // ---------------------------------------------------------------------

	// Friction Scale
	ImGui::Text("Friction Scale(XAxis)");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);
	float frictionScale = pMovement->GetFrictionScale();
	ImGui::DragFloat("##MovementFrictionScale", &frictionScale);
	pMovement->SetFrictionScale(frictionScale);
}