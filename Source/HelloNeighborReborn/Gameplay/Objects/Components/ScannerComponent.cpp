#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/ScannerComponent.h"
#include "Components/CapsuleComponent.h"
#include "NetworkingDistanceConstants.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Sosed.h"
#include "EngineUtils.h"
#include "Gameplay/Objects/Bulb.h"
#include "Gameplay/Objects/Flashlight.h"

UScannerComponent::UScannerComponent()
{
	PeripheralVisionAngle = 90.0f;
	SightRadius = 5000.0f;
	SensingInterval = 0.5f;
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = true;
	m_fTimer = 0.0f;
	m_fPeripheralVisionCosine = FMath::Cos(FMath::DegreesToRadians(PeripheralVisionAngle));
}

void UScannerComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UScannerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	m_fTimer += DeltaTime;
	const float fInterval = (GetWorld() && GetWorld()->GetNetMode() != NM_Standalone) ? FMath::Min(SensingInterval, 0.15f) : SensingInterval;
	if (fInterval <= m_fTimer)
	{
		m_fTimer = 0.0f;
		CheckHuman();
	}
}

bool UScannerComponent::IsVisibleActor(AActor* pActor)
{
	if (IsPointInSight(pActor->GetActorLocation(), true))
	{
		return HasLineOfSightTo(pActor);
	}
	ABulb* pBulb = Cast<ABulb>(pActor);
	if (pBulb && HasLineOfSightTo(pActor))
	{
		for (const FVector& Point : pBulb->m_Points)
		{
			if (IsPointInSight(Point, true))
			{
				return true;
			}
		}
	}
	AFlashlight* pFlashlight = Cast<AFlashlight>(pActor);
	if (pFlashlight && pFlashlight->IsOn())
	{
		if (IsPointInSight(pFlashlight->GetBeamLocation(), true))
		{
			return HasLineOfSightTo(pActor);
		}
	}
	return false;
}

void UScannerComponent::CheckHuman()
{
	m_fPeripheralVisionCosine = FMath::Cos(FMath::DegreesToRadians(PeripheralVisionAngle));
	if (GetWorld() && GetWorld()->GetNetMode() != NM_Standalone)
	{
		AHuman* pBest = nullptr; float fBest = MAX_FLT;
		for (TActorIterator<AHuman> It(GetWorld()); It; ++It)
		{
			if (!It->GetController() || It->GetState() == 4) continue;
			const float fD = FVector::DistSquared(It->GetActorLocation(), GetComponentLocation());
			ASosed* OwnerSosed = Cast<ASosed>(GetOwner());
			float fBias = (OwnerSosed && OwnerSosed->m_pHuman == *It) ? 0.5f : 1.0f;
			if (fD * fBias < fBest && IsPointInSight(It->GetActorLocation(), false) && HasLineOfSightTo(*It)) { pBest = *It; fBest = fD * fBias; }
		}
		return;
	}
	AHuman* pHuman = AHuman::FindHuman();
	if (pHuman && IsPointInSight(pHuman->GetActorLocation(), true) && HasLineOfSightTo(pHuman))
	{
		OnSeePawn.Broadcast(pHuman);
	}
}

bool UScannerComponent::IsPointInSight(const FVector& Location, bool bMaySkipChecks)
{
	if (!GetOwner())
	{
		return false;
	}
	FVector const SelfToOther = Location - GetComponentLocation();
	float const SelfToOtherDistSquared = SelfToOther.SizeSquared();
	if (SelfToOtherDistSquared > FMath::Square(SightRadius))
	{
		return false;
	}
	if (bMaySkipChecks && (FMath::Square(FMath::FRand()) * SelfToOtherDistSquared > FMath::Square(0.4f * SightRadius)))
	{
		return false;
	}
	FVector const SelfToOtherDir = SelfToOther.GetSafeNormal();
	FVector const MyFacingDir = GetComponentRotation().Vector();
	return ((SelfToOtherDir | MyFacingDir) >= m_fPeripheralVisionCosine);
}

bool UScannerComponent::HasLineOfSightTo(AActor* Other)
{
	if (!Other)
	{
		return false;
	}
	static FName NAME_LineOfSight = FName(TEXT("LineOfSight"));
	FCollisionQueryParams CollisionParms(NAME_LineOfSight, true, Other);
	CollisionParms.AddIgnoredActor(GetOwner());
	const FVector TargetLocation = Other->GetTargetLocation(GetOwner());
	const FVector ViewPoint = GetComponentLocation();
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, ViewPoint, TargetLocation, ECC_Visibility, CollisionParms))
	{
		ABulb* pBulb = Cast<ABulb>(Other);
		if (pBulb)
		{
			for (const FVector& Point : pBulb->m_Points)
			{
				FCollisionQueryParams PointParms(NAME_LineOfSight, true, NULL);
				PointParms.AddIgnoredActor(GetOwner());
				if (!GetWorld()->LineTraceTestByChannel(ViewPoint, Point, ECC_Visibility, PointParms))
				{
					return true;
				}
			}
		}
		AFlashlight* pFlashlight = Cast<AFlashlight>(Other);
		if (pFlashlight && pFlashlight->IsOn())
		{
			FCollisionQueryParams PointParms(NAME_LineOfSight, true, NULL);
			PointParms.AddIgnoredActor(GetOwner());
			if (!GetWorld()->LineTraceTestByChannel(ViewPoint, pFlashlight->GetBeamLocation(), ECC_Visibility, PointParms))
			{
				return true;
			}
		}
		return false;
	}
	return true;
}
