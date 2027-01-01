// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Stand.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

AStand::AStand()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	Part1StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part1StaticMeshComponent"));
	Part1StaticMeshComponent->AttachTo(StaticMeshComponent);
	Part1StaticMeshComponent->SetCanEverAffectNavigation(false);
	Part1StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Part1StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	Part2StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part2StaticMeshComponent"));
	Part2StaticMeshComponent->AttachTo(StaticMeshComponent);
	Part2StaticMeshComponent->SetCanEverAffectNavigation(false);
	Part2StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Part2StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	Part3StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part3StaticMeshComponent"));
	Part3StaticMeshComponent->AttachTo(StaticMeshComponent);
	Part3StaticMeshComponent->SetCanEverAffectNavigation(false);
	Part3StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Part3StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	Part4StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Part4StaticMeshComponent"));
	Part4StaticMeshComponent->AttachTo(StaticMeshComponent);
	Part4StaticMeshComponent->SetCanEverAffectNavigation(false);
	Part4StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Part4StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	FlatComponent->Type = EFlatType::FT_Static;

	ActionComponent->OnAction.BindUObject(this, &AStand::OnAction);
	HelperComponent->OnSaveState.AddUObject(this, &AStand::SaveStandState);
	HelperComponent->OnLoadState.AddUObject(this, &AStand::LoadStandState);
	HelperComponent->OnCompareState.AddUObject(this, &AStand::CompareStandState);
	HelperComponent->OnSaveGame.AddUObject(this, &AStand::SerializeStand);
	HelperComponent->OnLoadGame.AddUObject(this, &AStand::SerializeStand);
}

int32 AStand::NumParts() const
{
	if (!Part1StaticMeshComponent->StaticMesh)
	{
		return 0;
	}
	if (!Part2StaticMeshComponent->StaticMesh)
	{
		return 1;
	}
	if (!Part3StaticMeshComponent->StaticMesh)
	{
		return 2;
	}
	return Part4StaticMeshComponent->StaticMesh ? 4 : 3;
}

UStaticMeshComponent* AStand::GetPart(int32 Part) const
{
	switch (Part)
	{
	case 0: return Part1StaticMeshComponent;
	case 1: return Part2StaticMeshComponent;
	case 2: return Part3StaticMeshComponent;
	default: return Part4StaticMeshComponent;
	}
}

const FStandPart& AStand::GetPartData(int32 Part) const
{
	switch (Part)
	{
	case 0: return Part1Data;
	case 1: return Part2Data;
	case 2: return Part3Data;
	default: return Part4Data;
	}
}

void AStand::BeginPlay()
{
	Super::BeginPlay();

	for (int32 i = 0; i < NumParts(); ++i)
	{
		const FTransform Relative = GetPart(i)->GetRelativeTransform();
		PartStartRotation[i] = Relative.Rotator();
		PartStartLocation[i] = Relative.GetLocation();
	}
	SaveStandState(0);
}

void AStand::SetClosed(int32 Part)
{
	PartState[Part] = PS_Closed;
	GetPart(Part)->SetRelativeLocationAndRotation(PartStartLocation[Part], PartStartRotation[Part]);
	PartBlend[Part] = 0.0f;
}

void AStand::SetOpened(int32 Part)
{
	const FStandPart& Data = GetPartData(Part);
	PartState[Part] = PS_Open;
	GetPart(Part)->SetRelativeLocationAndRotation(PartStartLocation[Part] + Data.DeltaLocation, PartStartRotation[Part] + Data.DeltaRotation);
	PartBlend[Part] = 1.0f;
}

void AStand::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	for (int32 i = 0; i < NumParts(); ++i)
	{
		if (PartState[i] == PS_Closing)
		{
			PartBlend[i] -= DeltaSeconds;
			if (PartBlend[i] <= 0.0f)
			{
				SetClosed(i);
				continue;
			}
		}
		else if (PartState[i] == PS_Opening)
		{
			PartBlend[i] += DeltaSeconds;
			if (PartBlend[i] >= 1.0f)
			{
				SetOpened(i);
				continue;
			}
		}
		else
		{
			continue;
		}
		const FStandPart& Data = GetPartData(i);
		GetPart(i)->SetRelativeLocationAndRotation(PartStartLocation[i] + Data.DeltaLocation * PartBlend[i],
			PartStartRotation[i] + Data.DeltaRotation.GetNormalized() * PartBlend[i]);
	}
}

void AStand::OnAction(AActor* User, UPrimitiveComponent* HitComponent)
{
	for (int32 i = 0; i < NumParts(); ++i)
	{
		if (HitComponent == GetPart(i))
		{
			PartState[i] = PartState[i] == PS_Closed || PartState[i] == PS_Closing ? PS_Opening : PS_Closing;
			return;
		}
	}
}

bool AStand::AreAllClosed() const
{
	for (int32 i = 0; i < NumParts(); ++i)
	{
		if (PartState[i] != PS_Closed)
		{
			return false;
		}
	}
	return true;
}

bool AStand::IsInside(const FVector& Location) const
{
	const FBoxSphereBounds Bounds = GetRootPrimitive()->Bounds;
	return (GetActorLocation() - Location).Size2D() <= 30.0f
		&& Bounds.Origin.Z - Bounds.BoxExtent.Z < Location.Z
		&& Bounds.Origin.Z + Bounds.BoxExtent.Z > Location.Z;
}

void AStand::SaveStandState(int32 Slot)
{
	for (int32 i = 0; i < NumParts(); ++i)
	{
		bSavedClosed[Slot][i] = PartState[i] == PS_Closed || PartState[i] == PS_Closing;
	}
}

void AStand::LoadStandState(int32 Slot, bool bReset)
{
	for (int32 i = 0; i < NumParts(); ++i)
	{
		const bool bClosed = PartState[i] == PS_Closed || PartState[i] == PS_Closing;
		if (bReset)
		{
			if (bSavedClosed[Slot][i])
			{
				SetClosed(i);
			}
			else
			{
				SetOpened(i);
			}
		}
		else if (bSavedClosed[Slot][i] && !bClosed)
		{
			PartState[i] = PS_Closing;
		}
		else if (!bSavedClosed[Slot][i] && bClosed)
		{
			PartState[i] = PS_Opening;
		}
	}
}

void AStand::CompareStandState(int32 Slot, bool& bSame)
{
	for (int32 i = 0; bSame && i < NumParts(); ++i)
	{
		bSame = bSavedClosed[Slot][i] == (PartState[i] == PS_Closed || PartState[i] == PS_Closing);
	}
}

void AStand::SerializeStand(FArchive& Ar)
{
	for (int32 Slot = 0; Slot < 2; ++Slot)
	{
		for (int32 i = 0; i < 4; ++i)
		{
			Ar << bSavedClosed[Slot][i];
		}
	}
}
