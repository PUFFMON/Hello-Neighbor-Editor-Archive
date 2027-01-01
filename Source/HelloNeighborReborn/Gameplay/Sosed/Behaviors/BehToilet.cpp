#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehToilet.h"
#include "Gameplay/Objects/Toilet.h"
#include "Gameplay/Objects/WashStand.h"
#include "Gameplay/Sosed/Behaviors/BehWashHands.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehToilet::UBehToilet()
	: m_pToilet(NULL)
	, m_fTime(10.0f)
{
	m_strName = TEXT("BehToilet");
}

void UBehToilet::OnDestroy()
{
	m_pSosed->ResetAnimation();
	if (m_pSosed->AudioComponent->Sound == m_pSosed->Sounds.Toilet)
	{
		m_pSosed->AudioComponent->Stop();
	}
}

void UBehToilet::OnStart()
{
	if (m_pToilet)
	{
		UBehMove* pMove = CreateBehavior<UBehMove>(this);
		pMove->m_pTarget = m_pToilet;
		pMove->m_fYaw = 360.0f;
		m_nState = 4;
		return;
	}
	m_eExitCode = FAILED_CODE;
}

void UBehToilet::OnTick(float DeltaTime)
{
	m_fTime -= DeltaTime;
}

void UBehToilet::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 4)
	{
		if (eExitCode == SUCCESS_CODE)
		{
			m_pSosed->RotateTo(m_pToilet->GetActorLocation());
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pToilet->AnimToiletStart;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			m_nState = 23;
			return;
		}
		m_eExitCode = FAILED_CODE;
		return;
	}
	if (m_nState == 23)
	{
		if (m_fTime <= 0.0f)
		{
			if (m_pSosed->AudioComponent->Sound == m_pSosed->Sounds.Toilet)
			{
				m_pSosed->AudioComponent->Stop();
			}
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pToilet->AnimToiletEnd;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = true;
			m_nState = 31;
		}
		else
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pToilet->AnimToiletLoop;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			pAnim->m_bTickParent = true;
			m_pSosed->AudioComponent->SetSound(m_pSosed->Sounds.Toilet);
			m_pSosed->AudioComponent->Play();
		}
	}
	else if (m_nState == 24)
	{
		m_eExitCode = SUCCESS_CODE;
	}
	else if (m_nState == 31)
	{
		// a wash stand near: his hands washed
		FVector vLocation = m_pSosed->GetActorLocation();
		for (TGameObjectIterator<AWashStand> It; It; ++It)
		{
			if (It->IsActorInitialized() && It->HasActorBegunPlay() && (vLocation - It->GetActorLocation()).Size() < 1000.0f)
			{
				CreateBehavior<UBehWashHands>(this)->m_pWashStand = *It;
				m_nState = 24;
				return;
			}
		}
		m_eExitCode = SUCCESS_CODE;
	}
}
