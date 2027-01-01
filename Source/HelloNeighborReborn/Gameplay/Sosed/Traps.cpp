// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/Traps.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Bed.h"
#include "Gameplay/Objects/Bucket.h"
#include "Gameplay/Objects/Camera.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Cupboard.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Mantrap.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Sosed/Tasks/SosedSearch.h"
#include "Gameplay/World/LogicVolume.h"

ATraps::ATraps()
{
	PrimaryActorTick.bCanEverTick = true;
}

ATraps* ATraps::Get()
{
	return FindFirstActor<ATraps>();
}

void ATraps::BeginPlay()
{
	Super::BeginPlay();

	PathTime = 0.0f;
	Human = AHuman::Get();
	CreatePlaces();
}

void ATraps::OnActorDestroyed(AActor* Actor)
{
	for (FTrapPlace& Place : Places)
	{
		Place.Items.Remove((AFlatActor*)Actor);
	}
}

// ---------------------------------------------------------------- Watching the player

bool ATraps::IsHumanAt(const FVector& Location) const
{
	const FVector Delta = Human->GetActorLocation() - Location;
	return Delta.Size2D() <= Human->GetCapsuleComponent()->GetScaledCapsuleRadius()
		&& FMath::Abs(Delta.Z) <= Human->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
}

void ATraps::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// He is gone in the ending
	if (!Human || Human->IsPendingKill())
	{
		return;
	}
	PathTime += DeltaSeconds;
	if (PathTime < 0.15f)
	{
		return;
	}
	PathTime = FMath::Fmod(PathTime, 0.3f);

	if (Path.Num() == 0 || !IsHumanAt(Path.Last()))
	{
		Path.Add(Human->GetActorLocation() - FVector(0.0f, 0.0f, Human->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()));
	}
	for (FTrapPlace& Place : Places)
	{
		if (!Place.Bed && !Place.Cupboard && IsHumanAt(Place.Location))
		{
			Place.VisitTime = 0.0f;
			if (!Place.bInside)
			{
				Place.bInside = true;
				++Place.VisitCount;
			}
		}
		else
		{
			Place.bInside = false;
		}
	}
}

// ---------------------------------------------------------------- Places

// Joins crossings that are less than 200 away from the first one of a group
static TArray<FTrapCrossing> JoinCrossings(const TArray<FTrapCrossing>& List)
{
	TArray<TArray<FTrapCrossing>> Groups;
	for (const FTrapCrossing& Crossing : List)
	{
		TArray<FTrapCrossing>* Found = nullptr;
		for (TArray<FTrapCrossing>& Group : Groups)
		{
			if (FVector::Dist(Group[0].Location, Crossing.Location) < 200.0f)
			{
				Found = &Group;
				break;
			}
		}
		if (!Found)
		{
			Found = &Groups[Groups.AddDefaulted()];
		}
		Found->Add(Crossing);
	}

	TArray<FTrapCrossing> Joined;
	for (const TArray<FTrapCrossing>& Group : Groups)
	{
		FTrapCrossing Center;
		Center.Location = FVector::ZeroVector;
		Center.Count = 0;
		for (const FTrapCrossing& Crossing : Group)
		{
			Center.Location += Crossing.Location;
			Center.Count += Crossing.Count;
		}
		Center.Location /= Group.Num();
		Joined.Add(Center);
	}
	return Joined;
}

const TArray<FTrapCrossing>& ATraps::FindCrossings()
{
	Crossings.Empty();
	for (int32 First = 2; First < Path.Num() - 1; ++First)
	{
		const FVector& A = Path[First - 2];
		const FVector& B = Path[First - 1];
		for (int32 Second = First; Second + 1 < Path.Num(); ++Second)
		{
			const FVector& C = Path[Second];
			const FVector& D = Path[Second + 1];
			const float Cross = (B.X - A.X) * (D.Y - C.Y) - (B.Y - A.Y) * (D.X - C.X);
			if (Cross == 0.0f)
			{
				continue;
			}
			const float T = ((C.X - A.X) * (D.Y - C.Y) - (C.Y - A.Y) * (D.X - C.X)) / Cross;
			const float U = ((C.X - A.X) * (B.Y - A.Y) - (C.Y - A.Y) * (B.X - A.X)) / Cross;
			if (T >= 0.0f && T <= 1.0f && U >= 0.0f && U <= 1.0f)
			{
				FTrapCrossing Crossing;
				Crossing.Location = FVector(A.X + (B.X - A.X) * T, A.Y + (B.Y - A.Y) * T, FMath::Min(FMath::Min(A.Z, B.Z), FMath::Min(C.Z, D.Z)));
				Crossing.Count = 1;
				Crossings.Add(Crossing);
			}
		}
	}

	int32 OldNum;
	do
	{
		OldNum = Crossings.Num();
		Crossings = JoinCrossings(Crossings);
	}
	while (Crossings.Num() != OldNum);
	return Crossings;
}

static const FTrapCrossing* FindCrossingAt(const TArray<FTrapCrossing>& List, const FVector& Location)
{
	return List.FindByPredicate([&](const FTrapCrossing& Crossing) { return Crossing.Location == Location; });
}

void ATraps::CreatePlaces()
{
	FindCrossings();

	// Crossings that are gone
	Places.RemoveAll([&](const FTrapPlace& Place) { return Place.IsCrossing() && !FindCrossingAt(Crossings, Place.Location); });

	// New crossings, if nothing else is there
	const TArray<AFlatActor*> Items = SosedSearch::GetActors<AFlatActor>();
	for (const FTrapCrossing& Crossing : Crossings)
	{
		bool bFree = ALogicVolume::IsInside(EVolumeType::VT_Traps, Crossing.Location);
		for (const FTrapPlace& Place : Places)
		{
			if (Place.IsCrossing())
			{
				bFree &= Place.Location != Crossing.Location;
			}
			else
			{
				bFree &= (Place.Location - Crossing.Location).Size2D() >= 100.0f;
			}
		}
		for (const AFlatActor* Item : Items)
		{
			bFree &= Item->FlatComponent->Type != EFlatType::FT_Physic || FVector::Dist(Item->GetActorLocation(), Crossing.Location) >= 50.0f;
		}
		if (bFree)
		{
			FTrapPlace Place;
			Place.Location = Crossing.Location;
			Places.Add(Place);
		}
	}

	// Things in the trap volumes, each one once
	auto IsInVolume = [](const AActor* Actor) { return ALogicVolume::IsInside(EVolumeType::VT_Traps, Actor->GetActorLocation()); };
	for (AWindow* Window : SosedSearch::GetActors<AWindow>())
	{
		if (IsInVolume(Window) && !Places.ContainsByPredicate([&](const FTrapPlace& Place) { return Place.Window == Window; }))
		{
			FTrapPlace Place;
			Place.Window = Window;
			Place.Location = SosedSearch::GetCenter(Window);
			Places.Add(Place);
		}
	}
	for (ADoor* Door : SosedSearch::GetActors<ADoor>())
	{
		if (!Door->ActorHasTag(TEXT("exit")) && IsInVolume(Door) && !Places.ContainsByPredicate([&](const FTrapPlace& Place) { return Place.Door == Door; }))
		{
			FTrapPlace Place;
			Place.Door = Door;
			Place.Location = SosedSearch::GetCenter(Door);
			Places.Add(Place);
		}
	}
	for (const EPointType Type : { EPointType::PT_Important, EPointType::PT_Barricade })
	{
		for (APoint* Point : SosedSearch::GetActors<APoint>())
		{
			if (Point->Type == Type && IsInVolume(Point) && !Places.ContainsByPredicate([&](const FTrapPlace& Place) { return Place.Point == Point; }))
			{
				FTrapPlace Place;
				Place.Point = Point;
				Place.Location = Point->GetActorLocation();
				Places.Add(Place);
			}
		}
	}
	for (ABed* Bed : SosedSearch::GetActors<ABed>())
	{
		if (IsInVolume(Bed) && !Places.ContainsByPredicate([&](const FTrapPlace& Place) { return Place.Bed == Bed; }))
		{
			FTrapPlace Place;
			Place.Bed = Bed;
			Place.Location = SosedSearch::GetCenter(Bed);
			Places.Add(Place);
		}
	}
	for (ACupboard* Cupboard : SosedSearch::GetActors<ACupboard>())
	{
		if (IsInVolume(Cupboard) && !Places.ContainsByPredicate([&](const FTrapPlace& Place) { return Place.Cupboard == Cupboard; }))
		{
			FTrapPlace Place;
			Place.Cupboard = Cupboard;
			Place.Location = SosedSearch::GetCenter(Cupboard);
			Places.Add(Place);
		}
	}

	MaxWeight = 0.0f;
	for (FTrapPlace& Place : Places)
	{
		if (!Place.IsCrossing())
		{
			Place.Weight = Place.VisitCount;
		}
		else if (const FTrapCrossing* Crossing = FindCrossingAt(Crossings, Place.Location))
		{
			Place.Weight = Crossing->Count;
		}
		MaxWeight = FMath::Max(MaxWeight, Place.Weight);
	}
	for (FTrapPlace& Place : Places)
	{
		if (MaxWeight > 0.0f)
		{
			Place.Weight /= MaxWeight;
		}
		Place.VisitTime = 3600.0f;
		Place.Unknown_3C = 0;
	}
}

// ---------------------------------------------------------------- Setting traps

struct FNewTrap
{
	FVector Location;
	FTrapPlace* Place;

	bool operator<(const FNewTrap& Other) const { return Place->Weight < Other.Place->Weight; }
};

static void AddNewTrap(TArray<FNewTrap>& List, const FVector& Location, FTrapPlace* Place)
{
	FNewTrap Trap;
	Trap.Location = Location;
	Trap.Place = Place;
	List.Add(Trap);
}

void ATraps::NextRound()
{
	CreatePlaces();
	if (MaxWeight <= 2.0f)
	{
		return;
	}
	TArray<FNewTrap> Mantraps;
	TArray<FNewTrap> Cameras;

	for (FTrapPlace& Place : Places)
	{
		if (Place.Items.Num() > 0 || !Place.Door)
		{
			continue;
		}
		ADoor* Door = Place.Door;
		if (Place.Weight > 0.4f || Place.VisitCount > 2)
		{
			if (!Door->Chair && Door->bCanChairLock && !Door->bBroken && ChairClass)
			{
				if (AChair* Chair = GetWorld()->SpawnActor<AChair>(ChairClass))
				{
					Chair->SetDoor(Door);
					Chair->HelperComponent->SaveState(0);
					Place.Items.Add(Chair);
				}
			}
		}
		else if (Place.Weight > 0.2f)
		{
			bool bBucket = false;
			for (const ABucket* Bucket : SosedSearch::GetActors<ABucket>())
			{
				bBucket |= Bucket->Door == Door;
			}
			if (bBucket || Door->Chair)
			{
				continue;
			}
			if (FMath::Rand() % 100 >= 50)
			{
				AddNewTrap(Mantraps, Door->GetCenterPoint() - SosedSearch::GetDoorNormal(Door) * 40.0f, &Place);
			}
			else if (ABucket* Bucket = BucketClass ? GetWorld()->SpawnActor<ABucket>(BucketClass) : nullptr)
			{
				Bucket->SetDoor(Door);
				Bucket->HelperComponent->SaveState(0);
				Place.Items.Add(Bucket);
			}
		}
	}

	for (FTrapPlace& Place : Places)
	{
		if (Place.Items.Num() > 0 || !Place.Window || Place.Window->bBoarded)
		{
			continue;
		}
		AWindow* Window = Place.Window;
		if (Place.Weight > 0.4f || Place.VisitCount > 2)
		{
			Window->SetBoarded(true);
			Window->HelperComponent->SaveState(0);
		}
		else if (Place.Weight > 0.2f)
		{
			// A bear trap under the window, inside or outside
			FRotator Rotation = Window->GetActorRotation();
			Rotation.Yaw += 90.0f;
			const FVector Start = Window->GetCenterPoint() + Rotation.Vector() * (FMath::Rand() % 2 ? 80.0f : -80.0f);
			FHitResult Hit;
			if (GetWorld()->LineTraceSingleByChannel(Hit, Start, Start - FVector(0.0f, 0.0f, 500.0f), ECC_PhysicsBody)
				&& Hit.GetActor() && Hit.GetActor()->GetRootComponent() && !Hit.GetActor()->GetRootComponent()->IsSimulatingPhysics())
			{
				AddNewTrap(Mantraps, Hit.ImpactPoint, &Place);
			}
		}
	}

	for (FTrapPlace& Place : Places)
	{
		if (Place.Items.Num() == 0 && Place.Weight > 0.5f && !Place.Door && !Place.Window && !Place.Bed && !Place.Cupboard)
		{
			AddNewTrap(FMath::Rand() % 100 < 50 ? Mantraps : Cameras, Place.Location, &Place);
		}
	}

	for (FTrapPlace& Place : Places)
	{
		if (Place.Items.Num() == 0 && Place.Point && Place.Point->Type == EPointType::PT_Barricade)
		{
			PlaceBarricade(Place.Point->GetActorLocation(), Place.Items);
		}
	}

	// The most used places first. The exe adds the number of all traps up again and again, so it stops
	// long before there are 20 bear traps or 15 cameras in the level.
	Mantraps.Sort();
	int32 Count = 0;
	for (int32 Index = Mantraps.Num() - 1; Index >= 0; --Index)
	{
		Count += SosedSearch::GetActors<AMantrap>().Num();
		if (Count >= 20)
		{
			break;
		}
		if (AMantrap* Mantrap = PlaceMantrap(Mantraps[Index].Location))
		{
			Mantraps[Index].Place->Items.Add(Mantrap);
		}
	}
	Cameras.Sort();
	Count = 0;
	for (int32 Index = Cameras.Num() - 1; Index >= 0; --Index)
	{
		Count += SosedSearch::GetActors<ACamera>().Num();
		if (Count >= 15)
		{
			break;
		}
		if (ACamera* Camera = PlaceCamera(Cameras[Index].Location))
		{
			Cameras[Index].Place->Items.Add(Camera);
		}
	}
}

AMantrap* ATraps::PlaceMantrap(const FVector& Location)
{
	AMantrap* Mantrap = MantrapClass ? GetWorld()->SpawnActor<AMantrap>(MantrapClass) : nullptr;
	if (!Mantrap)
	{
		return nullptr;
	}
	FVector NewLocation = Location;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Mantrap);
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, Location + FVector(0.0f, 0.0f, 10.0f), Location - FVector(0.0f, 0.0f, 1000.0f), ECC_Flat, Params))
	{
		// Bottom of the trap on the floor
		const FBoxSphereBounds& Bounds = Mantrap->GetRootComponent()->Bounds;
		NewLocation = Hit.ImpactPoint;
		NewLocation.Z -= Bounds.Origin.Z - Bounds.BoxExtent.Z - Mantrap->GetActorLocation().Z;
	}
	Mantrap->SetActorLocation(NewLocation);
	Mantrap->Arm(EMantrapHost::MH_Sosed);
	Mantrap->HelperComponent->SaveState(0);
	return Mantrap;
}

ACamera* ATraps::PlaceCamera(const FVector& Location)
{
	ACamera* Camera = CameraClass ? GetWorld()->SpawnActor<ACamera>(CameraClass) : nullptr;
	if (!Camera)
	{
		return nullptr;
	}

	// The farthest point on the ceiling from which the place can be seen
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Camera);
	const FVector Start = Location + FVector(0.0f, 0.0f, 50.0f);
	float BestDistance = -1.0f;
	FVector Best = FVector::ZeroVector;
	for (int32 Yaw = 0; Yaw < 360; Yaw += 10)
	{
		for (int32 Pitch = 0; Pitch < 90; Pitch += 5)
		{
			FHitResult Hit;
			if (GetWorld()->LineTraceSingleByChannel(Hit, Start, Start + FRotator(Pitch, Yaw, 0.0f).Vector() * 1000.0f, ECC_PhysicsBody, Params)
				&& Hit.GetActor() && !Hit.GetActor()->IsA<ABlockingVolume>()
				&& -Hit.ImpactNormal.Z > 0.95f
				&& (Hit.Location - Location).Size2D() > 200.0f
				&& Hit.Location.Z > Location.Z + 150.0f
				&& FVector::Dist(Hit.Location, Location) > BestDistance)
			{
				Best = Hit.Location;
				BestDistance = FVector::Dist(Hit.Location, Location);
			}
		}
	}
	if (BestDistance < 0.0f)
	{
		Camera->Destroy();
		return nullptr;
	}

	UElectricComponent::Find(Camera)->bGenerator = true;
	const FBoxSphereBounds& Bounds = Camera->GetRootComponent()->Bounds;
	Best.Z -= Bounds.Origin.Z + Bounds.BoxExtent.Z - Camera->GetActorLocation().Z;
	Camera->SetActorLocation(Best);
	Camera->Place((Location - Camera->GetActorLocation()).GetSafeNormal());
	Camera->HelperComponent->SaveState(0);
	return Camera;
}

void ATraps::PlaceBarricade(const FVector& Location, TArray<AFlatActor*>& OutItems)
{
	if (BarricadeClasses.Num() == 0)
	{
		return;
	}

	// The narrowest way through the point, from wall to wall
	const float HalfHeight = Human ? Human->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() : 88.0f;
	const FVector Center = Location + FVector(0.0f, 0.0f, HalfHeight);
	FVector Walls[16];
	bool bWall[16];
	for (int32 Index = 0; Index < 16; ++Index)
	{
		FHitResult Hit;
		bWall[Index] = GetWorld()->LineTraceSingleByChannel(Hit, Center, Center + FRotator(0.0f, Index * 22.5f, 0.0f).Vector() * 1000.0f, ECC_Flat);
		Walls[Index] = Hit.ImpactPoint - FVector(0.0f, 0.0f, HalfHeight);
	}
	int32 Best = -1;
	for (int32 Index = 0; Index < 8; ++Index)
	{
		if (bWall[Index] && bWall[Index + 8]
			&& (Best < 0 || FVector::Dist(Walls[Index], Walls[Index + 8]) < FVector::Dist(Walls[Best], Walls[Best + 8])))
		{
			Best = Index;
		}
	}
	if (Best < 0)
	{
		return;
	}
	const FVector Direction = (Walls[Best + 8] - Walls[Best]).GetSafeNormal();
	const float Length = FVector::Dist(Walls[Best], Walls[Best + 8]);

	for (float Height = 0.0f; Height <= 200.0f; Height += 40.0f)
	{
		for (float Distance = 0.0f; Distance < Length; Distance += 40.0f)
		{
			for (int32 Try = 0; Try < 6; ++Try)
			{
				AFlatActor* Item = GetWorld()->SpawnActor<AFlatActor>(BarricadeClasses[FMath::Rand() % BarricadeClasses.Num()]);
				if (!Item)
				{
					continue;
				}
				Item->SetActorRotation(FRotator(0.0f, FMath::FRand() * 360.0f, 0.0f));
				const FVector Extent = Item->GetRootComponent()->Bounds.BoxExtent;
				const FVector Offset = Item->GetRootComponent()->Bounds.Origin - Item->GetActorLocation();
				FCollisionQueryParams Params;
				Params.AddIgnoredActor(Item);
				const FVector Start = Walls[Best] + Direction * Distance + FVector(0.0f, 0.0f, Height);
				FHitResult Hit;
				if (GetWorld()->LineTraceSingleByChannel(Hit, Start, Start - FVector(0.0f, 0.0f, 1000.0f), ECC_PhysicsBody, Params))
				{
					const FVector Place = Hit.ImpactPoint + FVector(0.0f, 0.0f, Extent.Z * 2.0f);
					FHitResult BoxHit;
					if (!GetWorld()->SweepSingleByChannel(BoxHit, Place + FVector(0.0f, 0.0f, 5.0f), Place, FQuat::Identity, ECC_PhysicsBody,
						FCollisionShape::MakeBox(Extent - FVector(2.0f)), Params))
					{
						Item->SetActorLocation(Hit.ImpactPoint - Offset + FVector(0.0f, 0.0f, Extent.Z));
						Item->FlatComponent->SetMode(EFlatMode::FM_Suspend);
						Item->HelperComponent->SaveState(0);
						OutItems.Add(Item);
						break;
					}
				}
				Item->Destroy();
			}
		}
	}
}
