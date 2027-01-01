// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bucket.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

ABucket::ABucket()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	FlatComponent->Type = EFlatType::FT_Physic;

	ApplyComponent->OnApply.BindUObject(this, &ABucket::OnApply);
	FlatComponent->OnModeChanged.AddUObject(this, &ABucket::OnModeChanged);
	HelperComponent->OnSaveState.AddUObject(this, &ABucket::SaveBucketState);
	HelperComponent->OnLoadState.AddUObject(this, &ABucket::LoadBucketState);
	HelperComponent->OnCompareState.AddUObject(this, &ABucket::CompareBucketState);
	HelperComponent->OnSaveGame.AddUObject(this, &ABucket::SaveBucketGame);
	HelperComponent->OnLoadGame.AddUObject(this, &ABucket::LoadBucketGame);
}

void ABucket::BeginPlay()
{
	Super::BeginPlay();

	SavedDoor[0] = Door;
}

void ABucket::BeginDestroy()
{
	Super::BeginDestroy();

	ClearDoor();
}

void ABucket::Destroyed()
{
	Super::Destroyed();

	ClearDoor();
}

void ABucket::ClearDoor()
{
	if (Door && Door->IsValidLowLevel() && !Door->IsPendingKill() && Door->GetWorld())
	{
		Door->Chair = nullptr;
		Door->UpdateNav();
	}
}

bool ABucket::OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent)
{
	ADoor* HitDoor = Cast<ADoor>(HitActor);
	if (HitDoor && HitDoor->AreAllClosed() && HitDoor->IsFront(User->GetActorLocation()) == HitDoor->bFrontal)
	{
		SetDoor(HitDoor);
		return true;
	}
	return false;
}

void ABucket::SetDoor(ADoor* NewDoor)
{
	Door = NewDoor;
	if (Door)
	{
		const FRotator DoorRotation = Door->GetActorRotation();
		const FRotator Delta = Door->BucketDeltaRotation;
		SetActorLocation(Door->GetRootPrimitive()->Bounds.Origin + DoorRotation.RotateVector(Door->BucketDeltaLocation));
		SetActorRotation(FRotator(DoorRotation.Pitch + Delta.Pitch, DoorRotation.Yaw + (Door->bFrontal ? 180.0f : 0.0f) + Delta.Yaw, DoorRotation.Roll + Delta.Roll));
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
	}
}

void ABucket::OnModeChanged(EFlatMode OldMode, EFlatMode NewMode)
{
	if (Door && OldMode == EFlatMode::FM_Fixed && NewMode != OldMode)
	{
		Door = nullptr;
	}
}

void ABucket::SaveBucketState(int32 Slot)
{
	SavedDoor[Slot] = Door;
}

void ABucket::LoadBucketState(int32 Slot, bool bReset)
{
	SetDoor(SavedDoor[Slot]);
}

void ABucket::CompareBucketState(int32 Slot, bool& bSame)
{
	if (bSame)
	{
		bSame = Door == SavedDoor[Slot];
	}
}

void ABucket::SaveBucketGame(FArchive& Ar)
{
	SaveActorName(Ar, SavedDoor[0]);
	SaveActorName(Ar, SavedDoor[1]);
}

void ABucket::LoadBucketGame(FArchive& Ar)
{
	SavedDoor[0] = Cast<ADoor>(LoadActorByName(Ar));
	SavedDoor[1] = Cast<ADoor>(LoadActorByName(Ar));
}
