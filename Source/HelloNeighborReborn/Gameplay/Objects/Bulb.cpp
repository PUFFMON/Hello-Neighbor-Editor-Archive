#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bulb.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Objects/BulbHolder.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Sosed/Sosed.h"

ABulb::ABulb()
	: m_bTicked(false)
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApply.BindUObject(this, &ABulb::OnApply);
	FlatComponent->OnModeChanged.AddUObject(this, &ABulb::OnChangeMode);
	FlatComponent->Type = EFlatType::FT_Physic;
	HelperComponent->OnTransformSave.AddUObject(this, &ABulb::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &ABulb::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &ABulb::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &ABulb::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &ABulb::OnReadState);
	m_Points.SetNum(9);
}

void ABulb::BeginPlay()
{
	AFlatActor::BeginPlay();
	trueBulbHolder[0] = BulbHolder;
	CalculateLight();
}

void ABulb::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
	m_bTicked = true;
}

void ABulb::PostBeginPlay()
{
	ElectricComponent->UpdateElectricity();
	if (HasElectricity())
	{
		OnLight();
	}
	else
	{
		OffLight();
	}
}

// The light went off or on: after the first Tick, a change the Neighbor can notice when the player switched something
// up the connections
void ABulb::OffLight()
{
	LightOff();
	if (m_bTicked && FindNotifier())
	{
		ChangeState(CS_CHANGE1);
	}
}

void ABulb::OnLight()
{
	LightOn();
	if (m_bTicked && FindNotifier())
	{
		ChangeState(CS_CHANGE1);
	}
}

void ABulb::SetBulbHolder(ABulbHolder* pHolder)
{
	for (int32 i = 0; i < ElectricComponent->m_ConnectTo.Num(); i++)
	{
		ABulbHolder* pOldHolder = Cast<ABulbHolder>(ElectricComponent->m_ConnectTo[i]);
		if (pOldHolder)
		{
			ElectricComponent->Disconnect(pOldHolder);
			i = 0;
		}
	}
	BulbHolder = pHolder;
	if (BulbHolder)
	{
		FRotator Rotation = BulbHolder->GetActorRotation() + BulbHolder->BulbDeltaRotation;
		SetActorLocation(BulbHolder->GetActorLocation() + Rotation.RotateVector(BulbHolder->BulbDeltaLocation));
		SetActorRotation(BulbHolder->GetActorRotation() + BulbHolder->BulbDeltaRotation);
		ElectricComponent->Connect(BulbHolder);
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
	}
	else
	{
		FlatComponent->SetMode(EFlatMode::FM_Free);
	}
}

void ABulb::OnTransformCheck(int32 Index, bool* pResult)
{
	if (*pResult)
	{
		*pResult = trueBulbHolder[Index] == BulbHolder;
	}
}

void ABulb::OnTransformSave(int32 Index)
{
	trueBulbHolder[Index] = BulbHolder;
}

void ABulb::OnTransformSet(int32 Index, bool bInstant)
{
	SetBulbHolder(trueBulbHolder[Index]);
}

void ABulb::OnWriteState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		FString Name;
		if (trueBulbHolder[i])
		{
			Name = trueBulbHolder[i]->GetName();
		}
		Ar << Name;
	}
}

void ABulb::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		FString Name;
		Ar << Name;
		if (Name.Len() > 0)
		{
			trueBulbHolder[i] = Cast<ABulbHolder>(UFlatStatics::FindActor(Name));
			check(trueBulbHolder[ i ]);
		}
		else
		{
			trueBulbHolder[i] = nullptr;
		}
	}
}

// Applied to a bulb holder: screwed into it
bool ABulb::OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent)
{
	ABulbHolder* pHolder = Cast<ABulbHolder>(pFlat);
	if (pHolder)
	{
		SetBulbHolder(pHolder);
		return true;
	}
	return false;
}

void ABulb::ChangeConnection()
{
	Super::ChangeConnection();
	if (HasElectricity())
	{
		OnLight();
	}
	else
	{
		OffLight();
	}
}

// Whether the light reaches the Neighbor (debug: draws the lit space; nothing calls it in this build)
bool ABulb::IsSosedInLight()
{
	if (!m_bTicked)
	{
		return false;
	}
	bool bLighted = false;
	ULightComponent* pLight = nullptr;
	GetLight(pLight);
	check(pLight);
	if (!pLight)
	{
		return false;
	}
	ASosed* pSosed = ASosed::FindSosed();
	FVector SosedLocation = pSosed->GetActorLocation();
	float fRadius = 1.0f;

	// the Neighbor is within the light's reach and nothing stands between them
	if (pLight->AffectsPrimitive(pSosed->GetCapsuleComponent()))
	{
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.bTraceComplex = true;
		Params.AddIgnoredActor(this);
		Params.AddIgnoredActor(pSosed);
		GetWorld()->LineTraceSingleByChannel(Hit, pLight->GetComponentLocation(), SosedLocation, ECC_PhysicsBody, Params);
		if (!GetWorld()->LineTraceTestByChannel(pLight->GetComponentLocation(), SosedLocation, ECC_Visibility, Params))
		{
			bLighted = true;
		}
	}
	DrawDebugLine(GetWorld(), pLight->GetComponentLocation(), SosedLocation, FColor::Yellow);

	// else the Neighbor sees a corner of the lit space below the light
	if (!bLighted)
	{
		FVector Location = pLight->GetComponentLocation();
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		if (GetWorld()->LineTraceSingleByChannel(Hit, Location, Location - FVector(0.0f, 0.0f, 10000.0f), ECC_PhysicsBody, Params))
		{
			// a spot light lights a square as wide as its cone at the floor
			USpotLightComponent* pSpotLight = Cast<USpotLightComponent>(pLight);
			if (pSpotLight)
			{
				fRadius = FVector::Dist(Hit.ImpactPoint, Location) * FMath::Sin(FMath::DegreesToRadians(pSpotLight->OuterConeAngle));
			}

			// the corners at the light (0-3) and at the floor (4-7)
			FVector Points[8];
			for (int32 i = 0; i < 2; i++)
			{
				Points[i * 4 + 0] = FVector(Location.X + fRadius, Location.Y + fRadius, i == 0 ? Location.Z : Hit.ImpactPoint.Z);
				Points[i * 4 + 1] = FVector(Location.X + fRadius, Location.Y - fRadius, i == 0 ? Location.Z : Hit.ImpactPoint.Z);
				Points[i * 4 + 2] = FVector(Location.X - fRadius, Location.Y - fRadius, i == 0 ? Location.Z : Hit.ImpactPoint.Z);
				Points[i * 4 + 3] = FVector(Location.X - fRadius, Location.Y + fRadius, i == 0 ? Location.Z : Hit.ImpactPoint.Z);
			}

			// the box
			DrawDebugLine(GetWorld(), Points[0], Points[1], FColor::Yellow, false, 10.0f);
			DrawDebugLine(GetWorld(), Points[1], Points[2], FColor::Yellow, false, 10.0f);
			DrawDebugLine(GetWorld(), Points[2], Points[3], FColor::Yellow, false, 10.0f);
			DrawDebugLine(GetWorld(), Points[3], Points[0], FColor::Yellow, false, 10.0f);

			DrawDebugLine(GetWorld(), Points[4], Points[5], FColor::Yellow, false, 10.0f);
			DrawDebugLine(GetWorld(), Points[5], Points[6], FColor::Yellow, false, 10.0f);
			DrawDebugLine(GetWorld(), Points[6], Points[7], FColor::Yellow, false, 10.0f);
			DrawDebugLine(GetWorld(), Points[7], Points[4], FColor::Yellow, false, 10.0f);

			DrawDebugLine(GetWorld(), Points[0], Points[4], FColor::Yellow, false, 10.0f);
			DrawDebugLine(GetWorld(), Points[1], Points[5], FColor::Yellow, false, 10.0f);
			DrawDebugLine(GetWorld(), Points[2], Points[6], FColor::Yellow, false, 10.0f);
			DrawDebugLine(GetWorld(), Points[3], Points[7], FColor::Yellow, false, 10.0f);

			// a corner the Neighbor sees
			FHitResult SosedHit;
			FCollisionQueryParams SosedParams;
			SosedParams.AddIgnoredActor(pSosed);
			for (int32 i = 0; i < 8; i++)
			{
				if (!GetWorld()->LineTraceSingleByChannel(SosedHit, SosedLocation, Points[i], ECC_PhysicsBody, SosedParams))
				{
					bLighted = true;
					break;
				}
			}
		}
	}
	return bLighted;
}

// Taken out of its holder (no longer fixed): unscrewed
void ABulb::OnChangeMode(EFlatMode OldMode, EFlatMode NewMode)
{
	if (BulbHolder && OldMode == EFlatMode::FM_Fixed && NewMode != EFlatMode::FM_Fixed)
	{
		for (int32 i = 0; i < ElectricComponent->m_ConnectTo.Num(); i++)
		{
			ABulbHolder* pHolder = Cast<ABulbHolder>(ElectricComponent->m_ConnectTo[i]);
			if (pHolder)
			{
				ElectricComponent->Disconnect(pHolder);
				i = 0;
			}
		}
		BulbHolder = nullptr;
	}
}

void ABulb::CalculateLight()
{
	ULightComponent* pLight = nullptr;
	GetLight(pLight);
	check(pLight);
	FVector Location = pLight->GetComponentLocation();
	FHitResult Hit;
	float fRadius = 1.0f;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (GetWorld()->LineTraceSingleByChannel(Hit, Location, Location - FVector(0.0f, 0.0f, 10000.0f), ECC_PhysicsBody, Params))
	{
		FVector Center = (Hit.ImpactPoint + Location) * 0.5f;
		USpotLightComponent* pSpotLight = Cast<USpotLightComponent>(pLight);
		if (pSpotLight)
		{
			fRadius = FVector::Dist(Hit.ImpactPoint, Location) * FMath::Sin(FMath::DegreesToRadians(pSpotLight->OuterConeAngle));
		}
		m_Points[8] = Center;
		for (int32 i = 0; i < 2; i++)
		{
			m_Points[i * 4 + 0] = FVector(Location.X + fRadius, Location.Y + fRadius, i == 0 ? Location.Z : Hit.ImpactPoint.Z);
			m_Points[i * 4 + 1] = FVector(Location.X + fRadius, Location.Y - fRadius, i == 0 ? Location.Z : Hit.ImpactPoint.Z);
			m_Points[i * 4 + 2] = FVector(Location.X - fRadius, Location.Y - fRadius, i == 0 ? Location.Z : Hit.ImpactPoint.Z);
			m_Points[i * 4 + 3] = FVector(Location.X - fRadius, Location.Y + fRadius, i == 0 ? Location.Z : Hit.ImpactPoint.Z);
		}
		for (int32 i = 0; i < 8; i++)
		{
			if (GetWorld()->LineTraceSingleByChannel(Hit, Center, m_Points[i], ECC_PhysicsBody, Params))
			{
				m_Points[i] = Hit.ImpactPoint;
			}
		}
	}
}
