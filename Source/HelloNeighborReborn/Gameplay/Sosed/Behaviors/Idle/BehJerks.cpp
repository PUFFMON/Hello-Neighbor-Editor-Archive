// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Idle/BehJerks.h"
#include "Framework/Util.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehJerks::UBehJerks()
{
	m_fTime = 20.0f;
	SetDebugName(TEXT("BehJerks"));
}

void UBehJerks::Initialize(float fTime)
{
	m_fTime = fTime;
}

void UBehJerks::OnStart()
{
	Super::OnStart();
	for (float a = 0.0f; a < 360.0f; a += 15.0f)
	{
		// a goes into the sine in degrees, the same as in the game
		const float fRadius = RandFloat(950.0f) + 50.0f;
		const FVector point = m_pSosed->GetActorLocation() + FVector(FMath::Sin(a) * fRadius, FMath::Cos(a) * fRadius, 0.0f);
		FVector vNavPoint;
		if (m_pSosed->ProjectPointToNavigation(point, vNavPoint))
		{
			CreateBehavior<UBehMove>(this)->FastInit(vNavPoint, 360.0f);
			SetState(EBehaviorState::BS_MOVE);
			return;
		}
	}
	Finish(EBehaviorExitCode::CODE_FAILED);
}

void UBehJerks::OnTick(float deltaTime)
{
	m_fTime -= deltaTime;
}

void UBehJerks::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	if (m_eState == EBehaviorState::BS_MOVE)
	{
		if (eExitCode == EBehaviorExitCode::CODE_OK)
		{
			UBehAnim* pBeh = CreateBehavior<UBehAnim>(this);
			pBeh->FastInit(m_pSosed->Animations.Training2, 1, false);
			pBeh->UpdateLaunchedBehavior();
			SetState(EBehaviorState::BS_LOOP);
		}
		else
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
		}
	}
	else if (m_eState == EBehaviorState::BS_LOOP)
	{
		if (m_fTime > 0.0f)
		{
			UBehAnim* pBeh = CreateBehavior<UBehAnim>(this);
			if (FMath::RandRange(0, 1) == 1)
			{
				pBeh->FastInit(m_pSosed->Animations.Training1, 3, false);
			}
			else
			{
				pBeh->FastInit(m_pSosed->Animations.Training2, 1, false);
			}
			pBeh->UpdateLaunchedBehavior();
		}
		else
		{
			SetState(EBehaviorState::BS_END);
			Finish(EBehaviorExitCode::CODE_OK);
		}
	}
}

void UBehJerks::OnDestroy()
{
	m_pSosed->ResetAnims();
}
