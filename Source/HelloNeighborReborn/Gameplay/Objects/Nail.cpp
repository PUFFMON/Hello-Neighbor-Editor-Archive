#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Nail.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/PuzzleSchool/Board.h"

ANail::ANail()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	HelperComponent->OnTransformSave.AddUObject(this, &ANail::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &ANail::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &ANail::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &ANail::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &ANail::OnReadState);
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->bIgnorePawns = true;
}

void ANail::BeginPlay()
{
	Super::BeginPlay();
	trueBoard[0] = Board;
}

void ANail::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void ANail::Empty()
{
	if (Board)
	{
		// the board falls with its last nail
		bool bLastNail = true;
		for (TGameObjectIterator<ANail> It; It; ++It)
		{
			ANail* pNail = *It;
			if (pNail->IsActorInitialized() && pNail != this && pNail->Board == Board)
			{
				bLastNail = false;
				break;
			}
		}
		if (bLastNail)
		{
			ABoard* pBoard = Board;
			pBoard->Door = nullptr;
			pBoard->AttacherComponent->AttachTo(nullptr);
			pBoard->FlatComponent->SetMode(EFlatMode::FM_Free);
		}
		Board = nullptr;
		AttacherComponent->AttachTo(nullptr);
		FlatComponent->SetMode(EFlatMode::FM_Free);
		PlaySound(EjectNailSound, true, true, GetCenter());
	}
}

void ANail::OnTransformCheck(int32 Index, bool* pResult)
{
	if (*pResult)
	{
		*pResult = Board == trueBoard[Index];
	}
}

void ANail::OnTransformSave(int32 Index)
{
	trueBoard[Index] = Board;
}

void ANail::OnTransformSet(int32 Index, bool bInstant)
{
	Board = trueBoard[Index];
	if (Board)
	{
		AttacherComponent->AttachTo(Board);
		FlatComponent->SetMode(EFlatMode::FM_Hold);
	}
	else
	{
		AttacherComponent->AttachTo(nullptr);
		FlatComponent->SetMode(EFlatMode::FM_Free);
	}
}

void ANail::OnWriteState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		FString Name;
		if (trueBoard[i])
		{
			Name = trueBoard[i]->GetName();
		}
		Ar << Name;
	}
}

void ANail::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		FString Name;
		Ar << Name;
		if (Name.Len() > 0)
		{
			trueBoard[i] = Cast<ABoard>(UFlatStatics::FindActor(Name));
		}
	}
}
