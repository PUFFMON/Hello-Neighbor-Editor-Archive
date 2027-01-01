// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Nail.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Board.h"
#include "Gameplay/Objects/Exit.h"

ANail::ANail()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Physic;

	HelperComponent->OnSaveState.AddUObject(this, &ANail::SaveNailState);
	HelperComponent->OnLoadState.AddUObject(this, &ANail::LoadNailState);
	HelperComponent->OnCompareState.AddUObject(this, &ANail::CompareNailState);
	HelperComponent->OnSaveGame.AddUObject(this, &ANail::SaveNailGame);
	HelperComponent->OnLoadGame.AddUObject(this, &ANail::LoadNailGame);
}

void ANail::BeginPlay()
{
	Super::BeginPlay();

	SavedBoard[0] = Board;
	if (Board)
	{
		SetBoard(Board);
	}
}

void ANail::SetBoard(ABoard* NewBoard)
{
	Board = NewBoard;
	if (Board)
	{
		const FLocrot& Delta = Slot == 0 ? Board->Nail1Delta : Slot == 1 ? Board->Nail2Delta : Slot == 2 ? Board->Nail3Delta : Board->Nail4Delta;
		StaticMeshComponent->DetachFromParent();
		PlaceOn(Board, Delta.Location, Delta.Rotation, false);
		FlatComponent->SetMode(EFlatMode::FM_Hold);
		StaticMeshComponent->AttachTo(Board->StaticMeshComponent, NAME_None, EAttachLocation::KeepWorldPosition);
	}
	else
	{
		FlatComponent->SetMode(EFlatMode::FM_Free);
	}
}

void ANail::PullOut()
{
	bool bLast = true;
	for (TObjectIterator<ANail> It; It; ++It)
	{
		if (It->IsActorInitialized() && *It != this && It->Board == Board)
		{
			bLast = false;
			break;
		}
	}

	// The check for a board is not in the original, which would crash here with a loose nail
	if (bLast && Board)
	{
		AExit* Exit = Board->Exit;
		Board->Exit = nullptr;
		Board->FlatComponent->SetMode(EFlatMode::FM_Free);
		if (Exit)
		{
			Exit->UpdateLocked();
		}
	}
	Board = nullptr;
	FlatComponent->SetMode(EFlatMode::FM_Free);
}

void ANail::SaveNailState(int32 StateSlot)
{
	SavedBoard[StateSlot] = Board;
}

void ANail::LoadNailState(int32 StateSlot, bool bReset)
{
	SetBoard(SavedBoard[StateSlot]);
}

void ANail::CompareNailState(int32 StateSlot, bool& bSame)
{
	if (bSame)
	{
		bSame = Board == SavedBoard[StateSlot];
	}
}

void ANail::SaveNailGame(FArchive& Ar)
{
	SaveActorName(Ar, SavedBoard[0]);
	SaveActorName(Ar, SavedBoard[1]);
}

void ANail::LoadNailGame(FArchive& Ar)
{
	SavedBoard[0] = Cast<ABoard>(LoadActorByName(Ar));
	SavedBoard[1] = Cast<ABoard>(LoadActorByName(Ar));
}
