// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Lock.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Door.h"

ALock::ALock()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Physic;

	HelperComponent->OnSaveState.AddUObject(this, &ALock::SaveLockState);
	HelperComponent->OnLoadState.AddUObject(this, &ALock::LoadLockState);
	HelperComponent->OnCompareState.AddUObject(this, &ALock::CompareLockState);
	HelperComponent->OnSaveGame.AddUObject(this, &ALock::SaveLockGame);
	HelperComponent->OnLoadGame.AddUObject(this, &ALock::LoadLockGame);
}

void ALock::BeginPlay()
{
	Super::BeginPlay();

	SavedDoor[0] = Door;
	if (Door)
	{
		SetDoor(Door);
	}
}

void ALock::SetDoor(ADoor* NewDoor)
{
	Door = NewDoor;
	if (Door)
	{
		StaticMeshComponent->DetachFromParent();
		PlaceOn(Door, Door->LockDelta.Location, Door->LockDelta.Rotation, false);
		FlatComponent->SetMode(EFlatMode::FM_Hold);
		StaticMeshComponent->AttachTo(Door->Part1StaticMeshComponent, NAME_None, EAttachLocation::KeepWorldPosition);
	}
	else
	{
		FlatComponent->SetMode(EFlatMode::FM_Free);
	}
}

void ALock::Unlock()
{
	ADoor* OldDoor = Door;
	Door = nullptr;
	FlatComponent->SetMode(EFlatMode::FM_Free);
	if (OldDoor)
	{
		OldDoor->UpdateLocked();
	}
}

void ALock::SaveLockState(int32 Slot)
{
	SavedDoor[Slot] = Door;
}

void ALock::LoadLockState(int32 Slot, bool bReset)
{
	SetDoor(SavedDoor[Slot]);
}

void ALock::CompareLockState(int32 Slot, bool& bSame)
{
	if (bSame)
	{
		bSame = Door == SavedDoor[Slot];
	}
}

void ALock::SaveLockGame(FArchive& Ar)
{
	SaveActorName(Ar, SavedDoor[0]);
	SaveActorName(Ar, SavedDoor[1]);
}

void ALock::LoadLockGame(FArchive& Ar)
{
	SavedDoor[0] = Cast<ADoor>(LoadActorByName(Ar));
	SavedDoor[1] = Cast<ADoor>(LoadActorByName(Ar));
}
