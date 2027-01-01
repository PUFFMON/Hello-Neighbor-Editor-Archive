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

void UBehTrap::Reload()
{
	UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
	pAnim->m_pAnimation = m_pTrap->AnimEndReload;
	pAnim->m_nCount = 1;
	pAnim->m_bRestore = false;
	m_pTrap->CheckEnable(m_pSosed);
	m_nState = 21;
}

void UBehTrap::OnStart()
{
	if (!m_pTrap)
	{
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_vLocation = m_vLocation - m_pSosed->GetActorForwardVector() * 100.0f;
		pMove->m_fYaw = 360.0f;
		m_nState = 45;
		return;
	}
	if (m_pTrap->GetTrapState() == TS_CLOSE)
	{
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
		m_pSosed->RotateTo(m_vLocation);
		m_pSosed->SetActorLocation(m_pSosed->GetActorLocation() - m_pSosed->GetActorForwardVector() * 30.0f);
		m_pSosed->SetTrap(m_vLocation, m_pTrap);
		check(m_pTrap);
		FRotator Rotation = m_pTrap->GetActorRotation();
		FVector vDirection = (m_vLocation - m_pSosed->GetActorLocation()).GetSafeNormal();
		Rotation.Yaw = vDirection.ToOrientationRotator().Yaw;
		m_pTrap->SetActorRotation(Rotation);
		Reload();
	}
}
