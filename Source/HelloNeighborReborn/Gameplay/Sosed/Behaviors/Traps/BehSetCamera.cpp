// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Traps/BehSetCamera.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/VideoCamera.h"
#include "HelloNeighborRebornGameMode.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehSetCamera::UBehSetCamera()
{
	m_pCamera = nullptr;
	m_vObservationPoint = FVector::ZeroVector;
	m_vInstallPoint = FVector::ZeroVector;
	m_vNormalInstallPoint = FVector::ZeroVector;
	SetDebugName(TEXT("BehSetCamera"));
}

void UBehSetCamera::Initialize(const FVector& vObservationPoint)
{
	m_vObservationPoint = vObservationPoint;
}

void UBehSetCamera::OnStart()
{
	Super::OnStart();
	FVector vTest;
	if (!m_pSosed->ProjectPointToNavigation(m_vObservationPoint, vTest))
	{
		Finish(EBehaviorExitCode::CODE_FAILED);
		return;
	}
	TArray<FVector> Camers;
	for (TObjectIterator<AVideoCamera> it; it; ++it)
	{
		AVideoCamera* pActor = *it;
		if (pActor->IsActorInitialized() && !pActor->IsGrab())
		{
			Camers.Add(pActor->GetActorLocation());
		}
	}

	// Look for a wall around, above the neighbor's head.
	const float fHeight = m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 2.0f + 100.0f;
	FVector vStartPoint = m_vObservationPoint + FVector(0.0f, 0.0f, fHeight);
	FHitResult HitFloor;
	if (GetWorld()->LineTraceSingleByChannel(HitFloor, m_vObservationPoint, m_vObservationPoint - FVector(0.0f, 0.0f, 1000.0f), ECollisionChannel::ECC_PhysicsBody))
	{
		vStartPoint = HitFloor.ImpactPoint + FVector(0.0f, 0.0f, fHeight);
	}
	for (float alpha = 0.0f; alpha < 360.0f; alpha += 15.0f)
	{
		const FVector direction = FRotator(0.0f, alpha, 0.0f).Vector();
		FHitResult hit;
		if (!GetWorld()->LineTraceSingleByChannel(hit, vStartPoint, vStartPoint + direction * 1000.0f, ECollisionChannel::ECC_PhysicsBody))
		{
			continue;
		}
		const bool bStatic = hit.GetComponent() && hit.GetComponent()->Mobility != EComponentMobility::Movable;
		if (AActor* pHitActor = hit.GetActor())
		{
			if (!bStatic || pHitActor->IsA<ABlockingVolume>())
			{
				continue;
			}
		}
		else if (!hit.GetComponent())
		{
			continue;
		}
		if (FVector::Dist(vStartPoint, hit.ImpactPoint) <= 200.0f)
		{
			continue;
		}
		const FVector vCameraPos = hit.ImpactPoint + hit.ImpactNormal * 40.0f;
		if (Camers.ContainsByPredicate([&vCameraPos](const FVector& vPos) { return FVector::Dist(vPos, vCameraPos) < 50.0f; }))
		{
			continue;
		}
		m_vInstallPoint = hit.ImpactPoint;
		m_vNormalInstallPoint = hit.ImpactNormal;
		UBehMove* pBeh = CreateBehavior<UBehMove>(this);
		const FVector vStandPos = m_vInstallPoint + m_vNormalInstallPoint * 150.0f;
		FVector vNavPos;
		pBeh->FastInit(m_pSosed->ProjectPointToNavigation(vStandPos, vNavPos) ? vNavPos : vStandPos, 360.0f);
		SetState(EBehaviorState::BS_MOVE_TO_POINT);
		return;
	}
	Finish(EBehaviorExitCode::CODE_FAILED);
}

void UBehSetCamera::OnRelease(EBehaviorExitCode eExitCode)
{
	if (eExitCode == EBehaviorExitCode::CODE_DESTROY)
	{
		return;
	}
	if (m_eState == EBehaviorState::BS_END)
	{
		Finish(EBehaviorExitCode::CODE_OK);
	}
	else if (m_eState == EBehaviorState::BS_MOVE_TO_POINT)
	{
		m_pSosed->RotationToPoint(m_vInstallPoint);
		m_pSosed->SetActorLocation(m_pSosed->GetActorLocation() - m_pSosed->GetActorForwardVector() * 30.0f);

		AActor* pHolderCamera = nullptr;
		m_pSosed->CreateHolderCamera(pHolderCamera);
		if (!pHolderCamera)
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			return;
		}
		pHolderCamera->SetActorLocation(m_vInstallPoint);
		pHolderCamera->SetActorRotation(m_vNormalInstallPoint.Rotation());

		AVideoCamera* pCamera = nullptr;
		m_pSosed->CreateCamera(pCamera);
		if (!pCamera)
		{
			Finish(EBehaviorExitCode::CODE_FAILED);
			return;
		}
		if (m_pSosed->m_pGeneralGenerator)
		{
			pCamera->ConnectTo(m_pSosed->m_pGeneralGenerator);
		}
		pCamera->SetActorLocation(m_vInstallPoint + m_vNormalInstallPoint * 40.0f);
		pCamera->SetObservationPoint(m_vObservationPoint);
		pCamera->ResetPositionLocationPoint();
		pCamera->OnChangeCamera();
		Finish(EBehaviorExitCode::CODE_OK);
	}
}
