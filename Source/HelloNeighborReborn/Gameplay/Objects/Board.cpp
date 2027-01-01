// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Board.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Exit.h"

ABoard::ABoard()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Physic;
	Slot = 0;

	HelperComponent->OnSaveState.AddUObject(this, &ABoard::SaveBoardState);
	HelperComponent->OnLoadState.AddUObject(this, &ABoard::LoadBoardState);
	HelperComponent->OnCompareState.AddUObject(this, &ABoard::CompareBoardState);
	HelperComponent->OnSaveGame.AddUObject(this, &ABoard::SaveBoardGame);
	HelperComponent->OnLoadGame.AddUObject(this, &ABoard::LoadBoardGame);
}

void ABoard::BeginPlay()
{
	Super::BeginPlay();

	SavedExit[0] = Exit;
	if (Exit)
	{
		SetExit(Exit);
	}
}

void ABoard::SetExit(AExit* NewExit)
{
	Exit = NewExit;
	if (Exit)
	{
		const FLocrot& Delta = Slot == 0 ? Exit->Board1Delta : Exit->Board2Delta;
		StaticMeshComponent->DetachFromParent();
		PlaceOn(Exit, Delta.Location, Delta.Rotation, false);
		FlatComponent->SetMode(EFlatMode::FM_Hold);
		StaticMeshComponent->AttachTo(Exit->Part1StaticMeshComponent, NAME_None, EAttachLocation::KeepWorldPosition);
	}
	else
	{
		FlatComponent->SetMode(EFlatMode::FM_Free);
	}
}

void ABoard::SaveBoardState(int32 StateSlot)
{
	SavedExit[StateSlot] = Exit;
}

void ABoard::LoadBoardState(int32 StateSlot, bool bReset)
{
	SetExit(SavedExit[StateSlot]);
}

void ABoard::CompareBoardState(int32 StateSlot, bool& bSame)
{
	if (bSame)
	{
		bSame = Exit == SavedExit[StateSlot];
	}
}

void ABoard::SaveBoardGame(FArchive& Ar)
{
	SaveActorName(Ar, SavedExit[0]);
	SaveActorName(Ar, SavedExit[1]);
}

void ABoard::LoadBoardGame(FArchive& Ar)
{
	SavedExit[0] = Cast<AExit>(LoadActorByName(Ar));
	SavedExit[1] = Cast<AExit>(LoadActorByName(Ar));
}
