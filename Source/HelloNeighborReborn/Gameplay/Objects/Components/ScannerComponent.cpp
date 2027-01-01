// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/ScannerComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Bulb.h"
#include "Gameplay/Objects/Flashlight.h"

UScannerComponent::UScannerComponent()
{
	PeripheralVisionAngle = 90.0f;
	SightRadius = 5000.0f;
	SensingInterval = 0.5f;
	PrimaryComponentTick.bCanEverTick = true;
	m_fTimer = 0.0f;
	PeripheralVisionCosine = FMath::Cos(FMath::DegreesToRadians(PeripheralVisionAngle));
}

void UScannerComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UScannerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	m_fTimer += DeltaTime;
	if (m_fTimer >= SensingInterval)
	{
		m_fTimer = 0.0f;
		CheckPawn();
	}
}

bool UScannerComponent::IsVisibleActor(const AActor* pActor) const
{
	if (IsSeePoint(pActor->GetActorLocation(), true))
	{
		return HasLineOfSightTo(pActor);
	}
	const ABulb* pBulb = Cast<ABulb>(pActor);
	if (pBulb && HasLineOfSightTo(pActor))
	{
		for (const FVector& Point : pBulb->GetBoundBoxLight())
		{
			if (IsSeePoint(Point, true))
			{
				return true;
			}
		}
	}
	const AFlashlight* pFlashlight = Cast<AFlashlight>(pActor);
	if (pFlashlight && pFlashlight->GetTumblerState() == ETumblerState::TUMBLER_ON)
	{
		for (const FVector& Point : pFlashlight->GetLightPoint())
		{
			if (IsSeePoint(Point, true))
			{
				return HasLineOfSightTo(pActor);
			}
		}
	}
	return false;
}

void UScannerComponent::CheckPawn()
{
	PeripheralVisionCosine = FMath::Cos(FMath::DegreesToRadians(PeripheralVisionAngle));
	AHuman* pHuman = AHuman::FindHuman();
	if (pHuman && IsSeePoint(pHuman->GetActorLocation(), true) && HasLineOfSightTo(pHuman))
	{
		OnSeePawn.Broadcast(pHuman);
	}
}

bool UScannerComponent::IsSeePoint(const FVector& vPos, bool bMaySkipChecks) const
{
	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return false;
	}
	const FVector SelfToOther = vPos - GetComponentLocation();
	const float SelfToOtherDistSquared = SelfToOther.SizeSquared();
	if (SelfToOtherDistSquared > FMath::Square(SightRadius))
	{
		return false;
	}
	// Far points are skipped now and then, so they are noticed later.
	if (bMaySkipChecks && (FMath::Square(FMath::FRand()) * SelfToOtherDistSquared > FMath::Square(0.4f * SightRadius)))
	{
		return false;
	}
	const FVector SelfToOtherDir = SelfToOther.GetSafeNormal();
	const FVector MyFacingDir = GetComponentRotation().Vector();
	return (SelfToOtherDir | MyFacingDir) >= PeripheralVisionCosine;
}

AController* UScannerComponent::GetSensorController() const
{
	AActor* SensorActor = GetOwner();
	if (AController* pController = Cast<AController>(SensorActor))
	{
		return pController;
	}
	APawn* pPawn = Cast<APawn>(SensorActor);
	return pPawn ? pPawn->Controller : nullptr;
}

bool UScannerComponent::HasLineOfSightTo(const AActor* Other) const
{
	if (!Other)
	{
		return false;
	}
	static const FName NAME_LineOfSight(TEXT("LineOfSight"));
	FCollisionQueryParams CollisionParms(NAME_LineOfSight, true, Other);
	CollisionParms.AddIgnoredActor(GetOwner());
	const FVector ViewPoint = GetComponentLocation();
	FHitResult hit;
	if (!GetWorld()->LineTraceSingleByChannel(hit, ViewPoint, Other->GetTargetLocation(GetOwner()), ECC_Visibility, CollisionParms))
	{
		const AHuman* pHuman = Cast<AHuman>(Other);
		if (!pHuman)
		{
			return true;
		}
		// At least two of three points of the body must be seen.
		int32 nIntersect = 1;
		if (!GetWorld()->LineTraceSingleByChannel(hit, ViewPoint, pHuman->BodyPointForScanner->GetComponentLocation(), ECC_Visibility, CollisionParms))
		{
			++nIntersect;
		}
		if (!GetWorld()->LineTraceSingleByChannel(hit, ViewPoint, pHuman->LegsPointForScanner->GetComponentLocation(), ECC_Visibility, CollisionParms))
		{
			++nIntersect;
		}
		return nIntersect > 1;
	}

	FCollisionQueryParams ColParams(NAME_LineOfSight, true);
	ColParams.AddIgnoredActor(GetOwner());
	if (const ABulb* pBulb = Cast<ABulb>(Other))
	{
		for (const FVector& Point : pBulb->GetBoundBoxLight())
		{
			if (!GetWorld()->LineTraceTestByChannel(ViewPoint, Point, ECC_Visibility, ColParams))
			{
				return true;
			}
		}
	}
	else if (const AFlashlight* pFlashlight = Cast<AFlashlight>(Other))
	{
		if (pFlashlight->GetTumblerState() == ETumblerState::TUMBLER_ON)
		{
			for (const FVector& Point : pFlashlight->GetLightPoint())
			{
				if (!GetWorld()->LineTraceTestByChannel(ViewPoint, Point, ECC_Visibility, ColParams))
				{
					return true;
				}
			}
		}
	}
	return false;
}
