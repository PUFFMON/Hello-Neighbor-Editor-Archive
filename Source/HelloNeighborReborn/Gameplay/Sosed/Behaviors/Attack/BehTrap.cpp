#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Attack/BehTrap.h"
#include "Gameplay/Objects/Trap.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehTrap::UBehTrap()
	: m_pTrap(NULL)
{
	m_strName = TEXT("BehTrap");
}

// The end of the reload animation, and the trap opened by the Neighbor (ATrap::CheckEnable opens closed traps only;
// opened by him, the trap does not count as changed)
void UBehTrap::Reload()
{
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	pAnim->m_pAnimation = m_pTrap->AnimEndReload;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = false;
	m_pTrap->CheckEnable(m_pSosed);
	m_nState = 21;
}

// States:
//   45 walking to the place of a new trap
//   28 the start of the reload animation of a trap that went off
//   21 the end of the reload animation (Reload): done
// The children's codes do not matter (only a break stops it).
void UBehTrap::OnStart()
{
	if (!m_pTrap)
	{
		// to the place, 100 short of it (in the direction he faces now; he steps back 30 more there before setting
		// the trap)
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_vLocation = m_vLocation - m_pSosed->GetActorForwardVector() * 100.0f;
		pMove->m_fYaw = 360.0f;
		m_nState = 45;
		return;
	}
	if (m_pTrap->GetTrapState() == TS_CLOSE)
	{
		// a trap that went off: charged again, turned away from him
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pTrap->AnimStartReload;
		pAnim->m_nCount = 1;
		pAnim->m_bRestore = false;
		m_pSosed->RotateTo(m_pTrap->GetActorLocation());
		FVector vDirection = (m_pTrap->GetActorLocation() - m_pSosed->GetActorLocation()).GetSafeNormal();
		FRotator Rotation = m_pTrap->GetActorRotation();
		Rotation.Yaw = vDirection.ToOrientationRotator().Yaw;
		m_pTrap->SetActorRotation(Rotation);
		m_nState = 28;
		return;
	}
	// (open already)
	m_eExitCode = SUCCESS_CODE;
}

void UBehTrap::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 21)
	{
		m_eExitCode = SUCCESS_CODE;
	}
	else if (m_nState == 28)
	{
		Reload();
	}
	else if (m_nState == 45)
	{
		// at the place (100 short of it): turned to it, a step back so that the trap does not catch him at once
		// when it opens
		m_pSosed->RotateTo(m_vLocation);
		m_pSosed->SetActorLocation(m_pSosed->GetActorLocation() - m_pSosed->GetActorForwardVector() * 30.0f);
		// the Neighbor's blueprint spawns the trap at the place (ASosed::SetTrap, a blueprint event that hands the
		// trap back); there must be one now
		// (the reload animation then opens it)
		m_pSosed->SetTrap(m_vLocation, m_pTrap);
		check(m_pTrap);
		// turned the way he looks at the place
		FRotator Rotation = m_pTrap->GetActorRotation();
		FVector vDirection = (m_vLocation - m_pSosed->GetActorLocation()).GetSafeNormal();
		Rotation.Yaw = vDirection.ToOrientationRotator().Yaw;
		m_pTrap->SetActorRotation(Rotation);
		Reload();
	}
}
