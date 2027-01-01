#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "Gameplay/Human/Human.h"

UBehavior::UBehavior()
	: m_pSosed(NULL)
	, m_pHuman(NULL)
	, m_nState(0)
	, m_strName(TEXT("UnknownBehavior"))
	, m_pParent(NULL)
	, m_eClassType(BEH_UNKNOWN)
	, m_bStarted(false)
	, m_bTickParent(false)
	, m_bTickAlways(false)
{
	m_eExitCode = UNKNOWN_CODE;
}

void UBehavior::BeginDestroy()
{
	Super::BeginDestroy();
}

UWorld* UBehavior::GetWorld() const
{
	return m_pSosed->GetWorld();
}

void UBehavior::Create()
{
}

void UBehavior::Tick(float DeltaTime)
{
	if (m_pSosed && m_pSosed->m_pHuman && m_pHuman != m_pSosed->m_pHuman && m_pSosed->GetWorld() && m_pSosed->GetWorld()->GetNetMode() != NM_Standalone) m_pHuman = m_pSosed->m_pHuman;
	if (!m_bStarted)
	{
		m_bStarted = true;
		OnStart();
	}
	if (m_pSosed->IsVisibleHuman() && m_pSosed->GetState() == ENeighborState::NS_HUNT)
	{
		m_pSosed->SetState(ENeighborState::NS_ATTACK);
	}
	OnTick(DeltaTime);
	if (m_bTickParent && m_pParent)
	{
		m_pParent->Tick(DeltaTime);
	}
}

void UBehavior::Release()
{
	check(m_eExitCode != UNKNOWN_CODE);
	if (m_pParent)
	{
		m_pParent->OnReturn(m_eExitCode);
	}
	OnDestroy();
	ConditionalBeginDestroy();
}

void UBehavior::Finish(EExitCode eExitCode)
{
	check(eExitCode != UNKNOWN_CODE);
	m_eExitCode = eExitCode;
}

void UBehavior::OnReturn(EExitCode eExitCode)
{
}

bool UBehavior::InTrap(ATrap* pTrap)
{
	if (m_pParent)
	{
		return m_pParent->InTrap(pTrap);
	}
	return false;
}

EBehaviorMode UBehavior::GetSosedMode()
{
	return EBehaviorMode::BM_Unknown;
}

bool UBehavior::IsStoppable()
{
	return true;
}

void UBehavior::OnStart()
{
}

void UBehavior::OnDestroy()
{
}

void UBehavior::OnTick(float DeltaTime)
{
}

bool UBehavior::OnListen(const FSound& Sound, const FVector& Location, AFlatActor* pActor)
{
	return false;
}

bool UBehavior::OnCrash(AFlatActor* pActor)
{
	return false;
}

bool UBehavior::OnLook(AFlatActor* pActor)
{
	return false;
}

bool UBehavior::OnEffect(ESosedEffect eEffect, AActor* pActor)
{
	return false;
}

FVector UBehavior::OnGetSpeed()
{
	return FVector::ZeroVector;
}

bool UBehavior::OnAnimNotify(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation)
{
	return false;
}

bool UBehavior::OnScanChanged(bool bInterrupt)
{
	return false;
}

bool UBehavior::OnHit(AActor* pActor)
{
	return false;
}

void UBehavior::Init(UBehavior* pParent)
{
	m_pParent = pParent;
	m_pSosed = ASosed::FindSosed();
	m_pHuman = AHuman::FindHuman();
}

AHuman* UBehavior::GetHuman()
{
	if (m_pSosed && m_pSosed->m_pHuman && m_pSosed->GetWorld() && m_pSosed->GetWorld()->GetNetMode() != NM_Standalone) m_pHuman = m_pSosed->m_pHuman;
	if (!m_pHuman)
	{
		m_pHuman = AHuman::FindHuman();
		return m_pHuman;
	}
	return m_pHuman;
}

void UBehavior::NotifyAnim(UAnimNotify* pNotify, UAnimSequenceBase* pAnimation)
{
	if (!OnAnimNotify(pNotify, pAnimation) && m_pParent)
	{
		m_pParent->NotifyAnim(pNotify, pAnimation);
	}
}

void UBehavior::NotifyCrash(AFlatActor* pActor)
{
	if (!OnCrash(pActor) && m_pParent)
	{
		m_pParent->NotifyCrash(pActor);
	}
}

void UBehavior::NotifyEffect(ESosedEffect eEffect, AActor* pActor)
{
	if (!OnEffect(eEffect, pActor) && m_pParent)
	{
		m_pParent->NotifyEffect(eEffect, pActor);
	}
}

void UBehavior::NotifyNoise(const FSound& Sound, const FVector& Location, AFlatActor* pActor)
{
	if (!OnListen(Sound, Location, pActor) && m_pParent)
	{
		m_pParent->NotifyNoise(Sound, Location, pActor);
	}
}

void UBehavior::NotifyObjectMoved(AFlatActor* pActor)
{
	if (!OnLook(pActor) && m_pParent)
	{
		m_pParent->NotifyObjectMoved(pActor);
	}
}

void UBehavior::NotifyScanChanged(bool bInterrupt)
{
	if ((m_eExitCode != UNKNOWN_CODE || !OnScanChanged(bInterrupt)) && m_pParent)
	{
		m_pParent->NotifyScanChanged(bInterrupt);
	}
}

void UBehavior::NotifyHit(AActor* pActor)
{
	if (!OnHit(pActor) && m_pParent)
	{
		m_pParent->NotifyHit(pActor);
	}
}

UBehavior* UBehavior::GetChildBehavior()
{
	return NULL;
}

EBehaviorMode UBehavior::GetMode()
{
	return GetSosedMode();
}

bool UBehavior::IsInterruptable()
{
	return IsReleased() || IsStoppable();
}

void UBehavior::SetSosedSpeed(ESpeedCharacter eSpeed)
{
	m_pSosed->SetSpeed(eSpeed);
}
