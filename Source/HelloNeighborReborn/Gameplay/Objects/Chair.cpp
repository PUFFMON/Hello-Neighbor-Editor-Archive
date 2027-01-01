// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Chair.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

AChair::AChair()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	FlatComponent->Type = EFlatType::FT_Physic;

	ApplyComponent->OnApply.BindUObject(this, &AChair::OnApply);
	FlatComponent->OnModeChanged.AddUObject(this, &AChair::OnModeChanged);
	HelperComponent->OnSaveState.AddUObject(this, &AChair::SaveChairState);
	HelperComponent->OnLoadState.AddUObject(this, &AChair::LoadChairState);
	HelperComponent->OnCompareState.AddUObject(this, &AChair::CompareChairState);
	HelperComponent->OnSaveGame.AddUObject(this, &AChair::SaveChairGame);
	HelperComponent->OnLoadGame.AddUObject(this, &AChair::LoadChairGame);
}

void AChair::BeginPlay()
{
	Super::BeginPlay();

	SavedDoor[0] = Door;
}

void AChair::BeginDestroy()
{
	Super::BeginDestroy();

	ClearDoor();
}

void AChair::Destroyed()
{
	Super::Destroyed();

	ClearDoor();
}

void AChair::ClearDoor()
{
	if (Door && Door->IsValidLowLevel() && !Door->IsPendingKill() && Door->GetWorld())
	{
		Door->Chair = nullptr;
		Door->UpdateNav();
	}
}

bool AChair::OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent)
{
	ADoor* HitDoor = Cast<ADoor>(HitActor);
	if (HitDoor && HitDoor->AreAllClosed() && HitDoor->bCanChairLock && HitDoor->IsFront(User->GetActorLocation()))
	{
		SetDoor(HitDoor);
		return true;
	}
	return false;
}

void AChair::SetDoor(ADoor* NewDoor)
{
	if (Door)
	{
		Door->Chair = nullptr;
		Door->UpdateNav();
	}

	Door = NewDoor;
	if (Door)
	{
		const FRotator DoorRotation = Door->GetActorRotation();
		const FRotator Rotation(DoorRotation.Pitch + Door->ChairDeltaRotation.Pitch,
			DoorRotation.Yaw + (Door->bFrontal ? 0.0f : 180.0f) + Door->ChairDeltaRotation.Yaw,
			DoorRotation.Roll + Door->ChairDeltaRotation.Roll);
		SetActorLocation(Door->GetCenterPoint() + Rotation.RotateVector(LockDoorDelta.Location));
		SetActorRotation(FRotator(Rotation.Pitch + LockDoorDelta.Rotation.Pitch, Rotation.Yaw + LockDoorDelta.Rotation.Yaw, Rotation.Roll + LockDoorDelta.Rotation.Roll));
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
		Door->Chair = this;
		Door->UpdateNav();
	}
}

void AChair::OnModeChanged(EFlatMode OldMode, EFlatMode NewMode)
{
	if (Door && OldMode == EFlatMode::FM_Fixed && NewMode != OldMode)
	{
		Door->Chair = nullptr;
		Door->UpdateNav();
		Door = nullptr;
	}
}

void AChair::SaveChairState(int32 Slot)
{
	SavedDoor[Slot] = Door;
}

void AChair::LoadChairState(int32 Slot, bool bReset)
{
	SetDoor(SavedDoor[Slot]);
}

void AChair::CompareChairState(int32 Slot, bool& bSame)
{
	if (bSame)
	{
		bSame = Door == SavedDoor[Slot];
	}
}

void AChair::SaveChairGame(FArchive& Ar)
{
	SaveActorName(Ar, SavedDoor[0]);
	SaveActorName(Ar, SavedDoor[1]);
}

void AChair::LoadChairGame(FArchive& Ar)
{
	SavedDoor[0] = Cast<ADoor>(LoadActorByName(Ar));
	SavedDoor[1] = Cast<ADoor>(LoadActorByName(Ar));
}
