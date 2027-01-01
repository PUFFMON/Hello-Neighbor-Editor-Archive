#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bucket.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Sosed/Sosed.h"

ABucket::ABucket()
	: Door(nullptr)
{
	trueDoor[0] = trueDoor[1] = nullptr;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApply.BindUObject(this, &ABucket::OnApply);
	HelperComponent->OnTransformSave.AddUObject(this, &ABucket::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &ABucket::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &ABucket::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &ABucket::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &ABucket::OnReadState);
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ABucket::BeginPlay()
{
	Super::BeginPlay();
	trueDoor[0] = Door;
}

void ABucket::GoToInventory(AHuman* pHuman)
{
	Door = nullptr;
}

bool ABucket::OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent)
{
	ADoor* pDoor = Cast<ADoor>(pFlat);
	if (!pDoor || pDoor->GetDoorState() != EDoorState::DS_CLOSE || !pActor)
	{
		return false;
	}
	const bool bFront = pDoor->CheckFront(pActor->GetActorLocation());
	if (pDoor->bFrontal ? !bFront : bFront)
	{
		return false;
	}
	SetDoor(pDoor);
	return true;
}

void ABucket::SetDoor(ADoor* pDoor)
{
	Door = pDoor;
	if (!pDoor)
	{
		return;
	}
	FTransform Delta(DoorDelta.Rotation, DoorDelta.Location);
	if (pDoor->bFrontal)
	{
		Delta = Delta * FTransform(FRotator(0.0f, 180.0f, 0.0f));
	}
	SetActorTransform(Delta * pDoor->GetActorTransform());
	FlatComponent->SetMode(EFlatMode::FM_Fixed);
}

void ABucket::Fall(AHuman* pHuman)
{
	Door = nullptr;
	FlatComponent->SetMode(EFlatMode::FM_Free);
	if (pHuman)
	{
		pHuman->OnBucketFall();
	}
}

void ABucket::OnTransformCheck(int32 Index, bool* pResult)
{
	if (pResult)
	{
		*pResult = Door == trueDoor[Index];
	}
}

void ABucket::OnTransformSave(int32 Index)
{
	trueDoor[Index] = Door;
}

void ABucket::OnTransformSet(int32 Index, bool bInstant)
{
	SetDoor(trueDoor[Index]);
}

void ABucket::OnWriteState(FArchive& Ar)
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

void ABucket::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		FString Name;
		Ar << Name;
		trueDoor[i] = Name.Len() > 0 ? Cast<ADoor>(UFlatStatics::FindActor(Name)) : nullptr;
	}
}
