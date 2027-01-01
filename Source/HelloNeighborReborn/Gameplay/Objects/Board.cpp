// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Board.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"

ABoard::ABoard()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ABoard::BeginPlay()
{
	Super::BeginPlay();
}

void ABoard::SetDoor(ADoor* pDoor)
{
	Door = pDoor;
	if (pDoor)
	{
		AttacherComponent->AttachTo(pDoor);
		FlatComponent->SetMode(EFlatMode::FM_Hold);
	}
	else
	{
		AttacherComponent->Detach();
		FlatComponent->SetMode(EFlatMode::FM_Free);
	}
}

#if WITH_EDITOR
void ABoard::PreEditChange(UProperty* e)
{
	if (e && e->GetFName() == TEXT("Door"))
	{
		SetDoor(nullptr);
	}
	Super::PreEditChange(e);
}

void ABoard::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property && e.Property->GetFName() == TEXT("Door"))
	{
		SetDoor(Door);
	}
	Super::PostEditChangeProperty(e);
}
#endif
