// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehRadio.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Radio.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehRadio::UBehRadio()
{
	state = ES_PREPARE_CHAIR;
	m_pRadio = nullptr;
	pChair = nullptr;
	timeLeft = 0.0f;
	SetDebugName(TEXT("BehRadio"));
}

void UBehRadio::Init(ARadio* pRadio)
{
	m_pRadio = pRadio;
}

void UBehRadio::OnStart()
{
	Super::OnStart();
	CreateBehavior<UBehMove>(this)->FastInit2(m_pRadio, 360.0f);
	SetState(EBehaviorState::BS_MOVE);
}

void UBehRadio::OnTick(float DeltaTime)
{
}

void UBehRadio::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY || m_eState != EBehaviorState::BS_MOVE)
	{
		return;
	}
	if (eExitCode != EBehaviorExitCode::CODE_OK)
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
		return;
	}
	const FVector vStartPos = m_pRadio->GetStartTransform().GetLocation();
	m_pSosed->RotationToPoint(m_pRadio->GetActorLocation());
	if (FVector::Dist(m_pRadio->GetActorLocation(), vStartPos) < 10.0f)
	{
		if (m_pRadio->GetRadioState() == ERadioState::RADIO_OFF)
		{
			CreateBehavior<UBehAnim>(this)->FastInit(m_pRadio->AnimOnOff, 1, true);
			SetState(EBehaviorState::BS_START);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
	}
	else
	{
		m_pSosed->TakeObject(ESosedSocket::SS_Hand, m_pRadio);
		CreateBehavior<UBehMove>(this)->FastInit(vStartPos, 360.0f);
		SetState(EBehaviorState::BS_TO_STAND);
	}
}

bool UBehRadio::SelectRandomPlace()
{
	return false;
}

void UBehRadio::OnDestroy()
{
	m_pSosed->ResetAnims();
}
