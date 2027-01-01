// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehLookAround.h"
#include "Framework/Util.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehLookAround::UBehLookAround()
{
	m_bSeeAround = false;
	SetDebugName(TEXT("BehLookAround"));
}

void UBehLookAround::InitParam(bool bSeeAround)
{
	m_bSeeAround = bSeeAround;
}

void UBehLookAround::OnStart()
{
	SetState(EBehaviorState::BS_START);
	CreateBehavior<UBehAnim>(this)->FastInit(m_pSosed->Animations.LookAround, 1, false);
	m_HandleDelegate = m_pSosed->OnVisibleHuman.AddUObject(this, &UBehLookAround::OnVisibleHuman);
}

void UBehLookAround::OnVisibleHuman(AHuman* pHuman)
{
	const TArray<UBehavior*>& Behaviors = m_pSosed->GetBehaviors();
	for (int32 i = Behaviors.Num() - 1; i > 0; --i)
	{
		UBehavior* pBeh = Behaviors[i];
		pBeh->Finish(EBehaviorExitCode::CODE_DESTROY);
		if (pBeh == this)
		{
			break;
		}
	}
}

void UBehLookAround::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	if (GetState() == EBehaviorState::BS_START && m_bSeeAround)
	{
		CreateBehavior<UBehAnim>(this)->FastInit(m_pSosed->Animations.LookAround, 1, false);
		m_pSosed->SetActorRotationYaw(m_pSosed->GetActorRotation().Yaw + 180.0f);
		SetState(EBehaviorState::BS_END);
	}
	else if (GetState() == EBehaviorState::BS_START || GetState() == EBehaviorState::BS_END)
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
}

void UBehLookAround::OnDestroy()
{
	m_pSosed->ResetAnims();
	m_pSosed->OnVisibleHuman.Remove(m_HandleDelegate);
}
