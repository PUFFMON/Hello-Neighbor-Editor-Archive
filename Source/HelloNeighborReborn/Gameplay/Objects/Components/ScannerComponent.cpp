#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/ScannerComponent.h"
#include "Components/CapsuleComponent.h"
#include "NetworkingDistanceConstants.h"
#include "Gameplay/Human/Human.h"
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
	if (SensingInterval <= m_fTimer)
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
	if (pFlashlight && pFlashlight->GetTumblerState() == ETumblerState::TUMBLER_ON)
	{
		for (const FVector& Point : pFlashlight->m_Points)
		{
			if (IsPointInSight(Point, true))
			{
				return HasLineOfSightTo(pActor);
			}
		}
	}
	return false;
}

void UScannerComponent::CheckHuman()
{
	m_fPeripheralVisionCosine = FMath::Cos(FMath::DegreesToRadians(PeripheralVisionAngle));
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
	// check max sight distance
	float const SelfToOtherDistSquared = SelfToOther.SizeSquared();
	if (SelfToOtherDistSquared > FMath::Square(SightRadius))
	{
		return false;
	}
	// may skip if more than some fraction of maxdist away (longer time to acquire)
	if (bMaySkipChecks && (FMath::Square(FMath::FRand()) * SelfToOtherDistSquared > FMath::Square(0.4f * SightRadius)))
	{
		return false;
	}
	// check field of view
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
		// a bulb: to one of its points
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
		// a flashlight on: to one of the points of its beam
		AFlashlight* pFlashlight = Cast<AFlashlight>(Other);
		if (pFlashlight && pFlashlight->GetTumblerState() == ETumblerState::TUMBLER_ON)
		{
			for (const FVector& Point : pFlashlight->m_Points)
			{
				FCollisionQueryParams PointParms(NAME_LineOfSight, true, NULL);
				PointParms.AddIgnoredActor(GetOwner());
				if (!GetWorld()->LineTraceTestByChannel(ViewPoint, Point, ECC_Visibility, PointParms))
				{
					return true;
				}
			}
		}
		return false;
	}
	// the player: his body or his legs have to be in sight too
	AHuman* pHuman = Cast<AHuman>(Other);
	if (pHuman)
	{
		int32 nPoints = 1;
		if (!GetWorld()->LineTraceSingleByChannel(Hit, ViewPoint, pHuman->BodyPointForScanner->GetComponentLocation(), ECC_Visibility, CollisionParms))
		{
			nPoints++;
		}
		if (!GetWorld()->LineTraceSingleByChannel(Hit, ViewPoint, pHuman->LegsPointForScanner->GetComponentLocation(), ECC_Visibility, CollisionParms))
		{
			nPoints++;
		}
		return nPoints > 1;
	}
	return true;
}