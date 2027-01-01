#include "HelloNeighborReborn.h"
#include "Gameplay/PuzzleSchool/Board.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"

ABoard::ABoard()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	HelperComponent->OnTransformSave.AddUObject(this, &ABoard::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &ABoard::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &ABoard::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &ABoard::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &ABoard::OnReadState);
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->OnModeChanged.AddUObject(this, &ABoard::OnModeChanged);
}

void ABoard::OnModeChanged(EFlatMode OldMode, EFlatMode NewMode)
{
	if (Door && (NewMode == EFlatMode::FM_Free || NewMode == EFlatMode::FM_HumanHand ||
		NewMode == EFlatMode::FM_SosedHand || NewMode == EFlatMode::FM_Inventory))
	{
		ADoor* PreviousDoor = Door;
		Door = nullptr;
		AttacherComponent->AttachTo(nullptr);
		PreviousDoor->UpdateNavLinks();
	}
}

void ABoard::BeginPlay()
{
	Super::BeginPlay();
	trueDoor[0] = Door;
}

void ABoard::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void ABoard::OnTransformCheck(int32 Index, bool* pResult)
{
	if (*pResult)
	{
		*pResult = Door == trueDoor[Index];
	}
}

void ABoard::OnTransformSave(int32 Index)
{
	trueDoor[Index] = Door;
}

void ABoard::OnTransformSet(int32 Index, bool bInstant)
{
	ADoor* PreviousDoor = Door;
	Door = trueDoor[Index];
	if (Door)
	{
		FlatComponent->SetMode(EFlatMode::FM_Hold);
		AttacherComponent->AttachTo(Door);
	}
	else
	{
		AttacherComponent->AttachTo(nullptr);
		FlatComponent->SetMode(EFlatMode::FM_Free);
	}
	if (PreviousDoor) PreviousDoor->UpdateNavLinks();
	if (Door) Door->UpdateNavLinks();
}

void ABoard::OnWriteState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		FString Name;
		if (trueDoor[i])
		{
			Name = trueDoor[i]->GetName();
		}
		Ar << Name;
	}
}

void ABoard::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		FString Name;
		Ar << Name;
		if (Name.Len() > 0)
		{
			trueDoor[i] = Cast<ADoor>(UFlatStatics::FindActor(Name));
		}
	}
}
