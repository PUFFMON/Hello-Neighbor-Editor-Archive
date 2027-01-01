#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Behaviors/Attack/BehSetCamera.h"
#include "Gameplay/Objects/VideoCamera.h"
#include "Gameplay/Sosed/Behaviors/Base/BehMove.h"

UBehSetCamera::UBehSetCamera()
	: m_pCamera(NULL)
	, m_vLocation(FVector::ZeroVector)
	, m_vPosition(FVector::ZeroVector)
	, m_vNormal(FVector::ZeroVector)
{
	m_strName = TEXT("BehSetCamera");
}

void UBehSetCamera::OnStart()
{
	FVector vFloor;
	if (!m_pSosed->ProjectPoint(m_vLocation, vFloor))
	{
		m_eExitCode = FAILED_CODE;
		return;
	}
	TArray<FVector> Cameras;
	for (TGameObjectIterator<AVideoCamera> It; It; ++It)
	{
		if (It->IsActorInitialized() && !It->m_bTaken)
		{
			Cameras.Add(It->GetActorLocation());
		}
	}
	FVector vStart = m_vLocation + FVector(0.0f, 0.0f, m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 2.0f + 100.0f);
	FHitResult FloorHit;
	if (GetWorld()->LineTraceSingleByChannel(FloorHit, m_vLocation, m_vLocation - FVector(0.0f, 0.0f, 1000.0f), ECC_PhysicsBody, FCollisionQueryParams::DefaultQueryParam))
	{
		vStart = FloorHit.ImpactPoint + FVector(0.0f, 0.0f, m_pSosed->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 2.0f + 100.0f);
	}
	for (float fYaw = 0.0f; fYaw < 360.0f; fYaw += 15.0f)
	{
		FVector vDirection = FRotator(0.0f, fYaw, 0.0f).Vector();
		FHitResult Hit;
		if (!GetWorld()->LineTraceSingleByChannel(Hit, vStart, vStart + vDirection * 1000.0f, ECC_PhysicsBody, FCollisionQueryParams::DefaultQueryParam))
		{
			continue;
		}
		FVector vDelta = vStart - Hit.ImpactPoint;
		bool bStatic = false;
		if (Hit.GetComponent())
		{
			bStatic = Hit.GetComponent()->Mobility != EComponentMobility::Movable;
		}
		if ((!Hit.GetActor() && Hit.GetComponent()) || (Hit.GetActor() && bStatic && !Hit.GetActor()->GetClass()->IsChildOf(ABlockingVolume::StaticClass())))
		{
			if (vDelta.Size() > 200.0f)
			{
				if (!Cameras.ContainsByPredicate([&Hit](const FVector& vCamera) { return (vCamera - (Hit.ImpactPoint + Hit.ImpactNormal * 40.0f)).Size() < 50.0f; }))
				{
					m_vPosition = Hit.ImpactPoint;
					m_vNormal = Hit.ImpactNormal;
					UBehMove* pMove = CreateBehavior<UBehMove>(this);
					FVector vOffset = m_vNormal * 150.0f;
					FVector vLocation;
					if (!m_pSosed->ProjectPoint(m_vPosition + vOffset, vLocation))
					{
						vLocation = m_vPosition + vOffset;
					}
					pMove->m_vLocation = vLocation;
					pMove->m_fYaw = 360.0f;
					m_nState = 45;
					return;
				}
			}
		}
	}
	m_eExitCode = FAILED_CODE;
}

void UBehSetCamera::OnReturn(EExitCode eExitCode)
{
	if (eExitCode == BREAK_CODE)
	{
		return;
	}
	if (m_nState == 21)
	{
		m_eExitCode = SUCCESS_CODE;
		return;
	}
	if (m_nState == 45)
	{
		m_pSosed->RotateTo(m_vPosition);
		m_pSosed->SetActorLocation(m_pSosed->GetActorLocation() - m_pSosed->GetActorForwardVector() * 30.0f);
		AActor* pHolderCamera = NULL;
		m_pSosed->CreateHolderCamera(pHolderCamera);
		check(pHolderCamera);
		pHolderCamera->SetActorLocation(m_vPosition);
		pHolderCamera->SetActorRotation(m_vNormal.ToOrientationRotator());

		AVideoCamera* pCamera = NULL;
		m_pSosed->CreateCamera(pCamera);
		check(pCamera);
		if (!pCamera)
		{
			m_eExitCode = FAILED_CODE;
			return;
		}
		pCamera->Connect(m_pSosed->m_pGeneralGenerator);
		pCamera->SetActorLocation(m_vPosition + m_vNormal * 40.0f);
		pCamera->SetPoint(m_vLocation);
		pCamera->m_pHolderCamera = pHolderCamera;
		pCamera->ResetLocationPoint();
		m_eExitCode = SUCCESS_CODE;
	}
}
