// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Sosed/Navigation/NavAreas.h"
#include "AI/NavigationModifier.h"
#include "AI/NavigationOctree.h"
#include "AI/Navigation/NavigationSystem.h"

AMechanic::AMechanic()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	FlatComponent->Type = EFlatType::FT_Movable;
	ActionTime = 1.0f;

	ElectricComponent->OnSetOn.BindUObject(this, &AMechanic::OnSetOn);
	ElectricComponent->OnSetOff.BindUObject(this, &AMechanic::OnSetOff);
	ElectricComponent->OnTurnOn.BindUObject(this, &AMechanic::OnTurnOn);
	ElectricComponent->OnTurnOff.BindUObject(this, &AMechanic::OnTurnOff);
}

void AMechanic::BeginPlay()
{
	Super::BeginPlay();

	Init();
}

void AMechanic::Init()
{
	// The power can arrive before BeginPlay
	if (State == MS_None)
	{
		StartLocation = GetActorLocation();
		StartRotation = GetActorRotation();
		Blend = 0.0f;
		State = MS_AtStart;
	}
}

void AMechanic::OnSetOn()
{
	Init();
	SetActorLocation(StartLocation + DeltaLocation);
	SetActorRotation(StartRotation + DeltaRotation);
	State = MS_AtEnd;
	Blend = 1.0f;
	UNavigationSystem::UpdateNavOctree(this);
}

void AMechanic::OnSetOff()
{
	Init();
	SetActorLocation(StartLocation);
	SetActorRotation(StartRotation);
	State = MS_AtStart;
	Blend = 0.0f;
	UNavigationSystem::UpdateNavOctree(this);
}

void AMechanic::OnTurnOn()
{
	if (State == MS_Backward || State == MS_AtStart)
	{
		State = MS_Forward;
	}
}

void AMechanic::OnTurnOff()
{
	if (State == MS_Forward || State == MS_AtEnd)
	{
		State = MS_Backward;
	}
}

void AMechanic::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (State == MS_Forward)
	{
		Blend += DeltaSeconds / ActionTime;
		if (Blend >= 1.0f)
		{
			OnSetOn();
			return;
		}
	}
	else if (State == MS_Backward)
	{
		Blend -= DeltaSeconds / ActionTime;
		if (Blend <= 0.0f)
		{
			OnSetOff();
			return;
		}
	}
	else
	{
		return;
	}
	SetActorLocation(StartLocation + DeltaLocation * Blend);
	SetActorRotation(StartRotation + DeltaRotation.GetNormalized() * Blend);
	UNavigationSystem::UpdateNavOctree(this);
}

void AMechanic::GetNavigationData(FNavigationRelevantData& Data) const
{
	Data.Modifiers.Add(FAreaNavModifier(GetComponentsBoundingBox(false), FTransform::Identity, UNavArea_Mechanic::StaticClass()));
}

FBox AMechanic::GetNavigationBounds() const
{
	return GetComponentsBoundingBox(false);
}
