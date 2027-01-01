// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehWashBody.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Bath.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehWashBody::UBehWashBody()
{
	state = ES_TO_BATH;
	m_pBath = nullptr;
	m_fTime = 20.0f;
	SetDebugName(TEXT("BehWashBody"));
}

void UBehWashBody::Initialize(ABath* pBath, float* pTime)
{
	m_pBath = pBath;
	if (pTime)
	{
		m_fTime = *pTime;
	}
}

void UBehWashBody::OnStart()
{
	Super::OnStart();
	if (m_pBath)
	{
		CreateBehavior<UBehMove>(this)->FastInit2(m_pBath, 360.0f);
		state = ES_TO_BATH;
	}
	else
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
	}
}

void UBehWashBody::OnTick(float deltaTime)
{
	m_fTime -= deltaTime;
}

void UBehWashBody::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	switch (state)
	{
	case ES_TO_BATH:
	{
		if (eExitCode != EBehaviorExitCode::CODE_OK)
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			return;
		}
		m_pSosed->RotationToPoint(m_pBath->GetActorLocation());
		CreateBehavior<UBehAnim>(this)->FastInit(m_pBath->AnimBathOpenTap, 1, false);
		state = ES_OPEN;
		break;
	}
	case ES_OPEN:
		CreateBehavior<UBehAnim>(this)->FastInit(m_pBath->AnimBathIn, 1, false);
		state = ES_WASH;
		break;
	case ES_WASH:
	{
		UBehAnim* pBeh = CreateBehavior<UBehAnim>(this);
		if (m_fTime > 0.0f)
		{
			pBeh->FastInit(m_pBath->AnimBathWash, 1, false);
			pBeh->UpdateLaunchedBehavior();
		}
		else
		{
			pBeh->FastInit(m_pBath->AnimBathOut, 1, false);
			state = ES_EXIT;
		}
		break;
	}
	case ES_EXIT:
		CreateBehavior<UBehAnim>(this)->FastInit(m_pBath->AnimBathCloseTap, 1, true);
		state = ES_CLOSE;
		break;
	case ES_CLOSE:
		Finish(EBehaviorExitCode::CODE_OK);
		break;
	default:
		break;
	}
}

bool UBehWashBody::OnAnimNotify(UAnimNotify* pAnimNotify, UAnimSequenceBase* pAnimation)
{
	if (pAnimation == m_pBath->AnimBathOpenTap || pAnimation == m_pBath->AnimBathCloseTap)
	{
		m_pBath->EventAnimNotify(pAnimNotify, pAnimation);
		return true;
	}
	return false;
}

void UBehWashBody::OnDestroy()
{
	m_pSosed->ResetAnims();
}
