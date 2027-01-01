// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehSleep.h"
#include "Framework/Util.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"
#include "Gameplay/Objects/ArmChair.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Hunt/BehHunt.h"

UBehSleep::UBehSleep()
{
	m_fTimeSleep = 30.0f;
	m_pBed = nullptr;
	m_pArmChair = nullptr;
	m_pBehaviorSleep = nullptr;
	SetDebugName(TEXT("BehSleep"));
}

UBehSleep* UBehSleep::FastInit(AFlatActor* pRestObject, float _time)
{
	return this;
}

void UBehSleep::Initialize(AArmChair* pArmChair, float* pTimeSleep)
{
	m_pArmChair = pArmChair;
	if (pTimeSleep)
	{
		m_fTimeSleep = *pTimeSleep;
	}
}

void UBehSleep::Initialize(ABed* pBed, float* pTimeSleep)
{
	m_pBed = pBed;
	if (pTimeSleep)
	{
		m_fTimeSleep = *pTimeSleep;
	}
}

void UBehSleep::OnStart()
{
	if (m_pBed)
	{
		CreateBehavior<UBehMove>(this)->FastInit2(m_pBed, 360.0f);
		SetState(EBehaviorState::BS_TO_OBJECT);
	}
	else if (m_pArmChair)
	{
		CreateBehavior<UBehMove>(this)->FastInit2(m_pArmChair, 360.0f);
		SetState(EBehaviorState::BS_TO_OBJECT);
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

void UBehSleep::OnTick(float deltaTime)
{
	if (m_eState == EBehaviorState::BS_SLEEP_LOOP)
	{
		m_fTimeSleep -= deltaTime;
		if (m_fTimeSleep <= 0.0f && m_pBehaviorSleep)
		{
			// wakes up
			m_pBehaviorSleep->Finish(EBehaviorExitCode::CODE_OK);
			m_pBehaviorSleep = nullptr;
			m_pSosed->SetSleep(false);
			if (m_pSosed->AudioComponent->Sound == m_pSosed->Sounds.Sleep)
			{
				m_pSosed->AudioComponent->Stop();
			}
		}
	}
}

void UBehSleep::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	switch (m_eState)
	{
	case EBehaviorState::BS_TO_OBJECT:
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			if (m_pBed)
			{
				m_pSosed->RotationToPoint(m_pBed->GetActorLocation());
				CreateBehavior<UBehAnim>(this)->FastInit(m_pBed->AnimLayDown, 1, false);
				m_pSosed->SetSleep(true);
			}
			else if (m_pArmChair)
			{
				m_pSosed->RotationToPoint(m_pArmChair->GetActorLocation());
				CreateBehavior<UBehAnim>(this)->FastInit(m_pArmChair->AnimLayDown, 1, false);
				m_pSosed->SetSleep(true);
			}
			SetState(EBehaviorState::BS_SLEEP_START);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
		break;
	case EBehaviorState::BS_SLEEP_START:
		if (m_pBed)
		{
			UBehAnim* pBeh = CreateBehavior<UBehAnim>(this);
			pBeh->FastInit(m_pBed->AnimSleep, -1, false);
			pBeh->UpdateLaunchedBehavior();
			m_pBehaviorSleep = pBeh;
		}
		else if (m_pArmChair)
		{
			UBehAnim* pBeh = CreateBehavior<UBehAnim>(this);
			pBeh->FastInit(m_pArmChair->AnimSleep, -1, false);
			pBeh->UpdateLaunchedBehavior();
			m_pBehaviorSleep = pBeh;
		}
		SetState(EBehaviorState::BS_SLEEP_LOOP);
		if (m_pSosed->Sounds.Sleep)
		{
			m_pSosed->AudioComponent->SetSound(m_pSosed->Sounds.Sleep);
			m_pSosed->AudioComponent->Play();
		}
		break;
	case EBehaviorState::BS_SLEEP_LOOP:
		if (m_pBed)
		{
			CreateBehavior<UBehAnim>(this)->FastInit(m_pBed->AnimWeakUp, 1, false);
		}
		else if (m_pArmChair)
		{
			CreateBehavior<UBehAnim>(this)->FastInit(m_pArmChair->AnimWeakUp, 1, false);
		}
		SetState(EBehaviorState::BS_SLEEP_END);
		if (m_pSosed->AudioComponent->Sound == m_pSosed->Sounds.Sleep)
		{
			m_pSosed->AudioComponent->Stop();
		}
		break;
	case EBehaviorState::BS_SLEEP_END:
		Finish(EBehaviorExitCode::CODE_OK);
		break;
	default:
		break;
	}
}

void UBehSleep::OnDestroy()
{
	m_pSosed->ResetAnims();
	m_pSosed->SetSleep(false);
	if (m_pSosed->AudioComponent->Sound == m_pSosed->Sounds.Sleep)
	{
		m_pSosed->AudioComponent->Stop();
	}
}

bool UBehSleep::OnListen(const FSound& sound, const FVector& location, AFlatActor* pSource)
{
	if (m_eState != EBehaviorState::BS_SLEEP_LOOP)
	{
		return false;
	}
	if (m_pSosed->IsEyesOpened() || sound.Category == ESoundCategory::FSC_Danger)
	{
		if (!pSource && m_pSosed->CalcHumanTargetVisible() >= EVisibleLevel::VL_Green)
		{
			Finish(EBehaviorExitCode::CODE_OK);
			m_pSosed->SetState(ENeighborState::NS_HUNT);
		}
		else
		{
			m_pSosed->SetState(ENeighborState::NS_HUNT);
			InsertBehavior<UBehHunt>(nullptr, nullptr)->NotifyListen(sound, location, pSource);
			if (!pSource)
			{
				UGameplayStatics::PlaySoundAtLocation(GetWorld(), m_pSosed->Sounds.SwearSound, m_pSosed->GetActorLocation());
			}
		}
	}
	return true;
}
