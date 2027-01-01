// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Shark.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Water.h"

AShark::AShark()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	WaterComponent->Reaction = EWaterReaction::WR_Ignore;
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->Mode = EFlatMode::FM_Hold;
}

void AShark::BeginPlay()
{
	Super::BeginPlay();

	Water = nullptr;
	Human = nullptr;
	TargetTime = 0.0f;
}

AWater* AShark::FindWater() const
{
	const FBox Box = GetRootPrimitive()->Bounds.GetBox();
	for (TObjectIterator<AWater> It; It; ++It)
	{
		if (It->IsActorInitialized() && It->Mode == EWaterMode::WM_Liquid && Box.Intersect(It->GetRootPrimitive()->Bounds.GetBox()))
		{
			return *It;
		}
	}
	return nullptr;
}

FVector AShark::GetRandomTarget() const
{
	const FBox Box = Water->GetRootPrimitive()->Bounds.GetBox();
	return FVector(FMath::FRandRange(Box.Min.X, Box.Max.X), FMath::FRandRange(Box.Min.Y, Box.Max.Y), Box.Max.Z - 50.0f);
}

static bool OverlapsFlat(const FBox& A, const FBox& B)
{
	return A.Min.X <= B.Max.X && B.Min.X <= A.Max.X && A.Min.Y <= B.Max.Y && B.Min.Y <= A.Max.Y;
}

void AShark::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	Water = FindWater();
	if (!Water || (FlatComponent->Mode != EFlatMode::FM_Free && FlatComponent->Mode != EFlatMode::FM_Hold))
	{
		return;
	}
	if (FlatComponent->Mode != EFlatMode::FM_Hold)
	{
		FlatComponent->SetMode(EFlatMode::FM_Hold);
	}
	if (!Human)
	{
		Human = AHuman::Get();
	}

	const FBox WaterBox = Water->GetRootPrimitive()->Bounds.GetBox();
	bool bChase = false;
	if (Human)
	{
		const FBox HumanBox = Human->GetCapsuleComponent()->Bounds.GetBox();
		if (OverlapsFlat(WaterBox, HumanBox))
		{
			// Above the middle of the water it always follows, at the edge only if the player is in the water
			const float Edge = Human->GetCapsuleComponent()->GetScaledCapsuleRadius() * 3.0f;
			const FBox Middle(WaterBox.Min + FVector(Edge, Edge, 0.0f), WaterBox.Max - FVector(Edge, Edge, 0.0f));
			if (OverlapsFlat(Middle, HumanBox) || (HumanBox.Min.Z < WaterBox.Max.Z && HumanBox.Max.Z > WaterBox.Min.Z))
			{
				bChase = true;
				Target = Human->GetActorLocation();
				Target.Z = WaterBox.Max.Z - 5.0f;
			}
		}

		// Half as big as the shark
		const FBoxSphereBounds Bounds = GetRootPrimitive()->Bounds;
		const FBox Mouth(Bounds.Origin - Bounds.BoxExtent * 0.5f, Bounds.Origin + Bounds.BoxExtent * 0.5f);
		if (Human->Mode != HM_Caught && Mouth.Intersect(HumanBox))
		{
			Human->Caught(GetActorLocation());
		}
		if (Human->Mode == HM_Caught)
		{
			return;
		}
	}

	FVector ToTarget = Target - GetActorLocation();
	ToTarget.Z = 0.0f;
	FRotator Rotation = GetActorRotation();
	const float TargetYaw = ToTarget.GetSafeNormal().Rotation().Yaw;
	const float DeltaYaw = FRotator::NormalizeAxis(TargetYaw - Rotation.Yaw);
	const float Turn = (bChase ? 360.0f : 120.0f) * DeltaSeconds;
	Rotation.Yaw = FMath::Abs(DeltaYaw) < Turn ? TargetYaw : Rotation.Yaw + FMath::Sign(DeltaYaw) * Turn;
	SetActorRotation(Rotation);

	FVector Location = GetActorLocation() + GetActorRotation().Vector().GetSafeNormal2D() * (bChase ? 600.0f : 300.0f) * DeltaSeconds;
	Location.Z = WaterBox.Max.Z - 5.0f;
	SetActorLocation(Location);

	// Keep the whole shark inside the water
	const FBox Box = GetRootPrimitive()->Bounds.GetBox();
	if (Box.Min.X < WaterBox.Min.X)
	{
		Location.X += WaterBox.Min.X - Box.Min.X;
	}
	else if (Box.Max.X > WaterBox.Max.X)
	{
		Location.X += WaterBox.Max.X - Box.Max.X;
	}
	if (Box.Min.Y < WaterBox.Min.Y)
	{
		Location.Y += WaterBox.Min.Y - Box.Min.Y;
	}
	else if (Box.Max.Y > WaterBox.Max.Y)
	{
		Location.Y += WaterBox.Max.Y - Box.Max.Y;
	}
	SetActorLocation(Location);

	if (!bChase)
	{
		TargetTime -= DeltaSeconds;
		if (TargetTime <= 0.0f)
		{
			TargetTime = 2.0f;
			Target = GetRandomTarget();
		}
	}
}
