// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Base/BehJump.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Sosed/Behaviors/Base/BehAnim.h"

UBehJump::UBehJump()
{
	SetDebugName(TEXT("BehJump"));
}

UBehJump* UBehJump::FastInit(const FVector& _tgrLocation)
{
	tgrLocation = _tgrLocation;
	return this;
}

void UBehJump::OnStart()
{
	UWorld* pWorld = m_pSosed->GetWorld();
	const float fHalfHeight = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	FHitResult hit;
	FCollisionQueryParams params;
	params.AddIgnoredActor(m_pSosed);
	if (pWorld->LineTraceSingleByChannel(hit, tgrLocation + FVector(0.0f, 0.0f, 10.0f), tgrLocation - FVector(0.0f, 0.0f, fHalfHeight * 1.5f), ECC_PhysicsBody, params))
	{
		tgrLocation = hit.ImpactPoint + FVector(0.0f, 0.0f, fHalfHeight);
	}
	const FVector location = m_pSosed->GetActorLocation();
	m_pSosed->SetActorRotationYaw((tgrLocation - location).GetSafeNormal2D().Rotation().Yaw);
	deltaHeight = 100.0f;
	SetState(EBehaviorState::BS_START);
	UBehAnim* pNew = CreateBehavior<UBehAnim>(this);
	pNew->FastInit(m_pSosed->Animations.JumpStart, 1, false);
	pNew->UpdateLaunchedBehavior();
	const float downDeltaZ = location.Z + deltaHeight - tgrLocation.Z;
	float t2 = 0.0f;
	if (downDeltaZ > 0.0f)
	{
		t2 = FMath::Sqrt(downDeltaZ * -2.0f / pWorld->GetGravityZ());
	}
	else
	{
		deltaHeight = tgrLocation.Z - location.Z;
	}
	const float t1 = FMath::Sqrt(deltaHeight * -2.0f / pWorld->GetGravityZ());
	sumTime = t1 + t2;
	speedZ = -(pWorld->GetGravityZ() * t1);
	speedXY = FVector::Dist2D(tgrLocation, location) / sumTime;
	srcLocation = location;
	curTime = 0.0f;
	directionXY = (tgrLocation - location).GetSafeNormal2D();
}

void UBehJump::OnTick(float DeltaTime)
{
	curTime += DeltaTime;
	if (GetState() == EBehaviorState::BS_MOVE && curTime >= sumTime - 0.1f)
	{
		SetState(EBehaviorState::BS_END);
		CreateBehavior<UBehAnim>(this)->FastInit(m_pSosed->Animations.JumpEnd, 1, true);
	}
	if (curTime >= sumTime)
	{
		m_pSosed->SetActorLocation(tgrLocation);
		Finish(EBehaviorExitCode::CODE_OK);
	}
	else
	{
		FVector location = srcLocation + directionXY * speedXY * curTime;
		location.Z = srcLocation.Z + curTime * speedZ + 0.5f * m_pSosed->GetWorld()->GetGravityZ() * curTime * curTime;
		m_pSosed->SetActorLocation(location);
	}
	// glass in the way breaks
	TArray<FOverlapResult> overlaps;
	m_pSosed->GetWorld()->OverlapMultiByChannel(overlaps, m_pSosed->GetActorLocation(), m_pSosed->GetActorRotation().Quaternion(), ECC_GameTraceChannel2, m_pSosed->GetCapsuleComponent()->GetCollisionShape());
	for (int32 i = 0; i < overlaps.Num(); ++i)
	{
		AWindow* pWindow = Cast<AWindow>(overlaps[i].GetActor());
		if (!pWindow)
		{
			continue;
		}
		if (overlaps[i].Component == pWindow->GlassMeshComponent1 && !pWindow->bCrashed1)
		{
			pWindow->SetCrashed(0, true, true);
		}
		else if (overlaps[i].Component == pWindow->GlassMeshComponent2 && !pWindow->bCrashed2)
		{
			pWindow->SetCrashed(1, true, true);
		}
		else if (overlaps[i].Component == pWindow->GlassMeshComponent3 && !pWindow->bCrashed3)
		{
			pWindow->SetCrashed(2, true, true);
		}
	}
}

void UBehJump::OnRelease(EBehaviorExitCode eExitCode)
{
	if (GetState() == EBehaviorState::BS_START)
	{
		UBehAnim* pNew = CreateBehavior<UBehAnim>(this);
		pNew->FastInit(m_pSosed->Animations.JumpLoop, -1, false);
		pNew->UpdateLaunchedBehavior();
		SetState(EBehaviorState::BS_MOVE);
	}
}

bool UBehJump::IsSelfInterruptable()
{
	return false;
}
