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

// The wall: the place has to be on the navigation (else failed). From above the place (two of his heights plus 100
// over the floor below it, else over the place itself) every 15 degrees a line of 1000; the first wall hit (a component
// without an actor, or a static component of an actor that is not a blocking volume) farther than 200 whose camera
// spot (40 out of the wall) is 50 or more from every camera up already. He walks to 150 out of the wall (projected
// onto the navigation when it can be). No wall: failed.
void UBehSetCamera::OnStart()
{
	FVector vFloor;
	if (!m_pSosed->ProjectPoint(m_vLocation, vFloor))
	{
		m_eExitCode = FAILED_CODE;
		return;
	}
	// the cameras up already (not taken down by the player)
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
		// a wall: the level geometry, or a static actor that is not a blocking volume
		if ((!Hit.GetActor() && Hit.GetComponent()) || (Hit.GetActor() && bStatic && !Hit.GetActor()->GetClass()->IsChildOf(ABlockingVolume::StaticClass())))
		{
			if (vDelta.Size() > 200.0f)
			{
				// no camera next to the spot (40 out of the wall)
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

// States:
//   45 walking to the wall: turned to it, a step back (30); the holder at the wall turned out of it, the camera 40
//      out of the wall (fed by the general generator, looking at the place); done (no camera: failed)
//   21 (never set) done
// The camera's location point is reset (AFlatActor::ResetLocationPoint), so the Neighbor does not take it for a
// changed object. The children's codes do not matter (only a break stops it).
//
// The holder and the camera are blueprint classes of the level: the Neighbor's blueprint spawns them (the events
// hand them back). Both must come; without a camera the behavior fails.
//
// Notes on the original:
//   - OnStart projects the place onto the navigation only to know that it is reachable: the projected point is not
//     used, the lines start above the floor below the place (or above the place when there is no floor within 1000).
//   - The cameras counted are the ones not taken down by the player (AVideoCamera::m_bTaken), wherever they are.
//   - A hit is a wall when it has a component and no actor (the level geometry) or a static component of an actor
//     that is not a blocking volume; movable components (doors, objects) are not walls.
//   - The point he walks to is 150 out of the wall, on the navigation when it can be projected there.
//   - m_pCamera is never set; the camera is a local here.
//   - State 21 is handled but never set.
//   - The holder is turned the way the wall faces (its normal), the camera is put 40 out of the wall and looks at the
//     place (AVideoCamera::SetPoint).
//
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
