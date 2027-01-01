// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/Behavior.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/FlatActor.h"

UBehavior::UBehavior()
{
	m_eState = EBehaviorState::BS_UNKNOWN;
	m_srDebugName = TEXT("UnknownBehavior");
	m_pLaunchedBehavior = nullptr;
	m_eExitCode = EBehaviorExitCode::UNKNOWN_CODE;
	m_eClassType = EBehaviorClassType::BEH_UNKNOWN;
	m_bInitParams = false;
	m_pSosed = ASosed::FindSosed();
	m_pHuman = AHuman::FindHuman();
}

void UBehavior::BeginDestroy()
{
	Super::BeginDestroy();
}

void UBehavior::Create(AActor* pActor)
{
}

void UBehavior::Init(UBehavior* pLaunchedBehavior)
{
	m_pLaunchedBehavior = pLaunchedBehavior;
}

void UBehavior::Tick(float DeltaTime)
{
	if (!m_bInitParams)
	{
		m_bInitParams = true;
		OnStart();
	}
	if (m_pSosed->IsVisibleHuman() && m_pSosed->GetState() == ENeighborState::NS_HUNT && !m_pHuman->IsHome())
	{
		m_pSosed->SetState(ENeighborState::NS_ATTACK);
	}
	OnTick(DeltaTime);
	if (m_bUpdateLaunchedBehavior && m_pLaunchedBehavior)
	{
		m_pLaunchedBehavior->Tick(DeltaTime);
	}
}

void UBehavior::Release()
{
	if (m_pLaunchedBehavior)
	{
		m_pLaunchedBehavior->OnRelease(m_eExitCode);
	}
	OnDestroy();
	ConditionalBeginDestroy();
}

void UBehavior::Finish(EBehaviorExitCode eExitCode)
{
	m_eExitCode = eExitCode;
}

void UBehavior::OnRelease(EBehaviorExitCode eExitCode)
{
}

bool UBehavior::IsReleased() const
{
	return m_eExitCode != EBehaviorExitCode::UNKNOWN_CODE;
}

void UBehavior::DestroyBehavior()
{
	m_eExitCode = EBehaviorExitCode::CODE_DESTROY;
}

void UBehavior::SetDebugName(const FString& _debugName)
{
	m_srDebugName = _debugName;
}

UWorld* UBehavior::GetWorld() const
{
	return m_pSosed->GetWorld();
}

void UBehavior::SetState(EBehaviorState eState)
{
	m_eState = eState;
}

void UBehavior::UpdateLaunchedBehavior()
{
	m_bUpdateLaunchedBehavior = true;
}

void UBehavior::UpdateAlways()
{
	m_bUpdateAlways = true;
}

void UBehavior::SetClassType(EBehaviorClassType eClassType)
{
	m_eClassType = eClassType;
}

UBehavior* UBehavior::GetChildBehavior()
{
	return nullptr;
}

FString UBehavior::GetDebugHierarchi()
{
	return TEXT("");
}

bool UBehavior::IsInterruptable()
{
	return m_eExitCode != EBehaviorExitCode::UNKNOWN_CODE || IsSelfInterruptable();
}

bool UBehavior::IsSelfInterruptable()
{
	return true;
}

void UBehavior::OnStart()
{
}

ASosed* UBehavior::GetSosed()
{
	return m_pSosed;
}

AHuman* UBehavior::GetHuman()
{
	if (!m_pHuman)
	{
		m_pHuman = AHuman::FindHuman();
	}
	return m_pHuman;
}

EBehaviorMode UBehavior::GetSelfMode()
{
	return EBehaviorMode::BM_Unknown;
}

EBehaviorMode UBehavior::GetMode()
{
	return GetSelfMode();
}

void UBehavior::NotifyListen(const FSound& sound, const FVector& location, AFlatActor* pSource)
{
	for (UBehavior* pBehavior = this; pBehavior && !pBehavior->OnListen(sound, location, pSource); pBehavior = pBehavior->m_pLaunchedBehavior)
	{
	}
}

void UBehavior::NotifyCollide(AFlatActor* pObject)
{
	for (UBehavior* pBehavior = this; pBehavior && !pBehavior->OnCollide(pObject); pBehavior = pBehavior->m_pLaunchedBehavior)
	{
	}
}

void UBehavior::NotifyLook(AFlatActor* pObject)
{
	for (UBehavior* pBehavior = this; pBehavior && !pBehavior->OnLook(pObject); pBehavior = pBehavior->m_pLaunchedBehavior)
	{
	}
}

void UBehavior::NotifyHide(AFlatActor* pObject)
{
	for (UBehavior* pBehavior = this; pBehavior && !pBehavior->OnHide(pObject); pBehavior = pBehavior->m_pLaunchedBehavior)
	{
	}
}

void UBehavior::NotifyEffect(ESosedEffect effect, AFlatActor* pSource)
{
	for (UBehavior* pBehavior = this; pBehavior && !pBehavior->OnEffect(effect, pSource); pBehavior = pBehavior->m_pLaunchedBehavior)
	{
	}
}

void UBehavior::NotifyAnim(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation)
{
	for (UBehavior* pBehavior = this; pBehavior && !pBehavior->OnAnimNotify(pAnimNotify, pAnimation); pBehavior = pBehavior->m_pLaunchedBehavior)
	{
	}
}

void UBehavior::NotifyAddNewTask(bool bNeedRunTask)
{
	for (UBehavior* pBehavior = this; pBehavior; pBehavior = pBehavior->m_pLaunchedBehavior)
	{
		if (!pBehavior->IsReleased() && pBehavior->OnAddNewTask(bNeedRunTask))
		{
			return;
		}
	}
}

void UBehavior::NotifyHitObject(const AActor* pObject)
{
	for (UBehavior* pBehavior = this; pBehavior && !pBehavior->OnHitObject(pObject); pBehavior = pBehavior->m_pLaunchedBehavior)
	{
	}
}

bool UBehavior::InTrap(ATrap* pTrap)
{
	return m_pLaunchedBehavior ? m_pLaunchedBehavior->InTrap(pTrap) : false;
}

void UBehavior::SetSosedSpeed(ESpeedCharacter eSpeed)
{
	m_pSosed->SetSpeed(eSpeed);
}

FVector UBehavior::OnGetVelocity()
{
	return FVector::ZeroVector;
}

FVector UBehavior::GetVelocity()
{
	return OnGetVelocity();
}
