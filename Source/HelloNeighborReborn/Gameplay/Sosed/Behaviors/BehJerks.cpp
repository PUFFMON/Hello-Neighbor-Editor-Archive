#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehJerks.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehJerks::UBehJerks()
	: m_fTime(20.0f)
{
	m_strName = TEXT("BehJerks");
}

void UBehJerks::OnDestroy()
{
	m_pSosed->ResetAnimation();
}

void UBehJerks::OnStart()
{
	FVector vPlace;
	float fAngle = 0.0f;
	while (true)
	{
		float fDistance = FMath::FRandRange(50.0f, 1000.0f);
		FVector vLocation = m_pSosed->GetActorLocation();
		if (m_pSosed->ProjectPoint(FVector(FMath::Sin(fAngle) * fDistance + vLocation.X, FMath::Cos(fAngle) * fDistance + vLocation.Y, vLocation.Z), vPlace))
		{
			break;
		}
		fAngle += 15.0f;
		if (fAngle >= 360.0f)
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
	}
	UBehMove* pMove = CreateBehavior<UBehMove>(this);
	pMove->m_vLocation = vPlace;
	pMove->m_fYaw = 360.0f;
	m_nState = 4;
}

void UBehJerks::OnTick(float DeltaTime)
{
	m_fTime -= DeltaTime;
}

void UBehJerks::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 4)
	{
		if (eExitCode == SUCCESS_CODE)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pSosed->Animations.Training2;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			pAnim->m_bTickParent = true;
			m_nState = 20;
			return;
		}
		m_eExitCode = FAILED_CODE;
	}
	else if (m_nState == 20)
	{
		if (m_fTime <= 0.0f)
		{
			m_nState = 21;
			m_eExitCode = SUCCESS_CODE;
			return;
		}
		if (FMath::RandHelper(2) != 1)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pSosed->Animations.Training2;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			pAnim->m_bTickParent = true;
			return;
		}
		UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
		pAnim->m_pAnimation = m_pSosed->Animations.Training1;
		pAnim->m_nCount = 3;
		pAnim->m_bRestore = false;
		pAnim->m_bTickParent = true;
	}
}
