#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Magnet.h"
#include "Camera/CameraComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

AMagnet::AMagnet()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteract.BindUObject(this, &AMagnet::OnInteractChanged);
	InteractiveComponent->OnInteractEnd.BindUObject(this, &AMagnet::OnInteractChanged);
	InteractiveComponent->Type = EInteractiveType::IT_PressOnly;
	FlatComponent->Type = EFlatType::FT_Physic;
	Distance = 400.0f;
	Angle = 30.0f;
}

void AMagnet::BeginPlay()
{
	AFlatActor::BeginPlay();
	m_pHuman = NULL;
}

void AMagnet::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	if (!InteractiveComponent->bInteract || !m_pHuman)
	{
		return;
	}
	// pulls the objects (accelerating at 8000 up to 4000) to its center, a third of their radius off, and holds them
	float fAcceleration = DeltaSeconds * 8000.0f;
	for (int32 i = 0; i < m_Attracting.Num(); i++)
	{
		m_Attracting[i].fSpeed = FMath::Min(fAcceleration + m_Attracting[i].fSpeed, 4000.0f);
		float fStep = DeltaSeconds * m_Attracting[i].fSpeed;
		float fRadius = m_Attracting[i].pActor->GetRootComponent()->Bounds.SphereRadius;
		FVector vTarget = (m_Attracting[i].pActor->GetActorLocation() - GetCenter()).GetSafeNormal() * fRadius * 0.33f + GetCenter();
		FVector vDelta = vTarget - m_Attracting[i].pActor->GetActorLocation();
		if (vDelta.Size() > fStep)
		{
			m_Attracting[i].pActor->SetActorLocation(m_Attracting[i].pActor->GetActorLocation() + vDelta.GetSafeNormal() * fStep);
		}
		else
		{
			m_Attracting[i].pActor->SetActorLocation(vTarget);
			m_Attracting[i].pActor->AttacherComponent->AttachTo(this);
			m_Attached.Add(m_Attracting[i]);
			m_Attracting.RemoveAt(i);
			i--;
		}
	}
	if (m_Attracting.Num() + m_Attached.Num() >= 1)
	{
		return;
	}
	// looks for an object to pull
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	TArray<FOverlapResult> Overlaps;
	if (GetWorld()->OverlapMultiByChannel(Overlaps, GetCenter(), FRotator::ZeroRotator.Quaternion(), ECC_GameTraceChannel2, FCollisionShape::MakeSphere(Distance), Params))
	{
		for (int32 i = 0; i < Overlaps.Num() && m_Attracting.Num() + m_Attached.Num() < 1; i++)
		{
			if (!Overlaps[i].GetActor())
			{
				continue;
			}
			AFlatActor* pFlat = Cast<AFlatActor>(Overlaps[i].GetActor());
			if (!pFlat || !pFlat->FlatComponent->PhysicsProperties.bCanBeMagnetted || pFlat->FlatComponent->Type != EFlatType::FT_Physic || (pFlat->FlatComponent->Mode != EFlatMode::FM_Free && pFlat->FlatComponent->Mode != EFlatMode::FM_Suspend))
			{
				continue;
			}
			// in front of the player, or under his aim
			bool bSeen = false;
			FVector vToObject = (pFlat->GetCenter() - m_pHuman->Camera->GetComponentLocation()).GetSafeNormal();
			if (Angle * 0.5f < acosf(vToObject | m_pHuman->GetController()->GetControlRotation().Vector()) * 180.0f / PI)
			{
				FCollisionQueryParams AimParams;
				AimParams.AddIgnoredActor(this);
				AimParams.AddIgnoredActor(m_pHuman);
				FHitResult AimHit;
				if (GetWorld()->LineTraceSingleByChannel(AimHit, m_pHuman->Camera->GetComponentLocation(), m_pHuman->Camera->GetComponentLocation() + m_pHuman->GetController()->GetControlRotation().Vector() * Distance, ECC_PhysicsBody, AimParams) && AimHit.GetActor() == pFlat)
				{
					bSeen = true;
				}
			}
			else
			{
				bSeen = true;
			}
			bool bListed = false;
			for (int32 j = 0; j < m_Attracting.Num(); j++)
			{
				if (m_Attracting[j].pActor == pFlat)
				{
					bListed = true;
					break;
				}
			}
			if (!bListed)
			{
				for (int32 j = 0; j < m_Attached.Num(); j++)
				{
					if (m_Attached[j].pActor == pFlat)
					{
						bListed = true;
						break;
					}
				}
			}
			if (!bSeen || bListed)
			{
				continue;
			}
			// nothing between it and the player's camera but physics objects close to the magnet
			FCollisionQueryParams ViewParams;
			ViewParams.AddIgnoredActor(pFlat);
			ViewParams.AddIgnoredActor(this);
			ViewParams.AddIgnoredActor(m_pHuman);
			FHitResult ViewHit;
			if (GetWorld()->LineTraceSingleByChannel(ViewHit, pFlat->GetCenter(), m_pHuman->Camera->GetComponentLocation(), ECC_GameTraceChannel4, ViewParams))
			{
				AFlatActor* pHitFlat = ViewHit.GetActor() ? Cast<AFlatActor>(ViewHit.GetActor()) : NULL;
				if (!pHitFlat || pHitFlat->FlatComponent->Type != EFlatType::FT_Physic || (GetCenter() - pHitFlat->GetCenter()).Size() >= 80.0f)
				{
					continue;
				}
			}
			FMagnetObject Object;
			Object.pActor = pFlat;
			Object.fSpeed = 0.0f;
			m_Attracting.Add(Object);
			pFlat->FlatComponent->SetMode(EFlatMode::FM_HoldNoCollision);
		}
	}
}

void AMagnet::OnInteractChanged(AActor* pActor)
{
	m_pHuman = Cast<AHuman>(pActor);
	if (!InteractiveComponent->bInteract)
	{
		while (m_Attracting.Num() > 0)
		{
			m_Attracting[0].pActor->FlatComponent->SetMode(EFlatMode::FM_Free);
			m_Attracting.RemoveAt(0);
		}
		while (m_Attached.Num() > 0)
		{
			m_Attached[0].pActor->FlatComponent->SetMode(EFlatMode::FM_Free);
			m_Attached.RemoveAt(0);
		}
	}
}
