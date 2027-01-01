#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/BehSleep.h"
#include "Kismet/GameplayStatics.h"
#include "Gameplay/Objects/ArmChair.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehHunt.h"

UBehSleep::UBehSleep()
	: m_pBed(NULL)
	, m_pArmChair(NULL)
	, m_fTime(30.0f)
	, m_pSleepAnim(NULL)
{
	m_strName = TEXT("BehSleep");
}

void UBehSleep::OnDestroy()
{
	m_pSosed->ResetAnimation();
	m_pSosed->SetSleep(false);
	if (m_pSosed->AudioComponent->Sound == m_pSosed->Sounds.Sleep)
	{
		m_pSosed->AudioComponent->Stop();
	}
}

bool UBehSleep::OnListen(const FSound& Sound, const FVector& Location, AFlatActor* pActor)
{
	if (m_nState != 29)
	{
		return false;
	}
	// heard (awake, or a dangerous sound): up. Made by no one and he sees the player: hunting from here; else hunting what
	// he heard (made by no one: swearing)
	if (m_pSosed->m_bCanSee || Sound.Category == ESoundCategory::FSC_Danger)
	{
		if (!pActor && m_pSosed->CalcHumanZone(FRotator::ZeroRotator, true) != 0)
		{
			m_eExitCode = SUCCESS_CODE;
			m_pSosed->SetState(ENeighborState::NS_HUNT);
			return true;
		}
		m_pSosed->SetState(ENeighborState::NS_HUNT);
		InsertBehavior<UBehHunt>(NULL, NULL)->NotifyNoise(Sound, Location, pActor);
		if (!pActor)
		{
			UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pSosed->Sounds.SwearSound, m_pSosed->GetActorLocation());
		}
	}
	return true;
}

void UBehSleep::OnStart()
{
	UBehMove* pMove;
	if (m_pBed)
	{
		pMove = CreateBehavior<UBehMove>(this);
		pMove->m_pTarget = m_pBed;
	}
	else if (m_pArmChair)
	{
		pMove = CreateBehavior<UBehMove>(this);
		pMove->m_pTarget = m_pArmChair;
	}
	else
	{
		m_eExitCode = FAILED_CODE;
		return;
	}
	pMove->m_fYaw = 360.0f;
	m_nState = 27;
}

void UBehSleep::OnTick(float DeltaTime)
{
	if (m_nState == 29)
	{
		m_fTime -= DeltaTime;
		if (m_fTime <= 0.0f && m_pSleepAnim)
		{
			// time to get up
			m_pSleepAnim->m_eExitCode = SUCCESS_CODE;
			m_pSleepAnim = NULL;
			m_pSosed->SetSleep(false);
			if (m_pSosed->AudioComponent->Sound == m_pSosed->Sounds.Sleep)
			{
				m_pSosed->AudioComponent->Stop();
			}
		}
	}
}

void UBehSleep::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 27)
	{
		if (eExitCode != SUCCESS_CODE)
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
		// there: lies down
		if (m_pBed || m_pArmChair)
		{
			UBehAnim* pAnim;
			if (m_pBed)
			{
				m_pSosed->RotateTo(m_pBed->GetActorLocation());
				pAnim = CreateBehavior<UBehAnim>(this);
				pAnim->m_pAnimation = m_pBed->AnimLayDown;
			}
			else
			{
				m_pSosed->RotateTo(m_pArmChair->GetActorLocation());
				pAnim = CreateBehavior<UBehAnim>(this);
				pAnim->m_pAnimation = m_pArmChair->AnimLayDown;
			}
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
			m_pSosed->SetSleep(true);
		}
		m_nState = 28;
	}
	else if (m_nState == 28)
	{
		// asleep: the sleep animation looping (OnTick ends it), the sleep sound
		if (m_pBed || m_pArmChair)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pBed ? m_pBed->AnimSleep : m_pArmChair->AnimSleep;
			pAnim->m_nCount = -1;
			pAnim->m_bRestore = false;
			pAnim->m_bTickParent = true;
			m_pSleepAnim = pAnim;
		}
		m_nState = 29;
		m_pSosed->AudioComponent->SetSound(m_pSosed->Sounds.Sleep);
		m_pSosed->AudioComponent->Play();
	}
	else if (m_nState == 29)
	{
		// up
		if (m_pBed || m_pArmChair)
		{
			UBehAnim* pAnim = CreateBehavior<UBehAnim>(this);
			pAnim->m_pAnimation = m_pBed ? m_pBed->AnimWeakUp : m_pArmChair->AnimWeakUp;
			pAnim->m_nCount = 1;
			pAnim->m_bRestore = false;
		}
		m_nState = 30;
		if (m_pSosed->AudioComponent->Sound == m_pSosed->Sounds.Sleep)
		{
			m_pSosed->AudioComponent->Stop();
		}
	}
	else if (m_nState == 30)
	{
		m_eExitCode = SUCCESS_CODE;
	}
}
