#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Chair.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"

AChair::AChair()
	: Door(nullptr)
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApply.BindUObject(this, &AChair::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
	HelperComponent->OnTransformSave.AddUObject(this, &AChair::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &AChair::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &AChair::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &AChair::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &AChair::OnReadState);
}

void AChair::BeginPlay()
{
	Super::BeginPlay();
	trueDoor[0] = Door;
}

void AChair::GoToInventory(AHuman* pHuman)
{
	if (Door)
	{
		Door->SetBlockChair(nullptr);
	}
}

void AChair::SetDoor(ADoor* pDoor)
{
	if (!pDoor)
	{
		if (Door && (FlatComponent->Mode < EFlatMode::FM_HumanHand || FlatComponent->Mode > EFlatMode::FM_Inventory))
		{
			FlatComponent->SetMode(EFlatMode::FM_Free);
		}
	}
	else if (!Door)
	{
		if (pDoor->GetDirectionOpen().Y <= 0.0f)
		{
			SetActorTransform(m_TransformAboutDoor * FTransform(FRotator(0.0f, 180.0f, 0.0f)) * pDoor->GetActorTransform());
		}
		else
		{
			SetActorTransform(m_TransformAboutDoor * pDoor->GetActorTransform());
		}
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
	}
	Door = pDoor;
}

bool AChair::OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent)
{
	ADoor* pDoor = Cast<ADoor>(pFlat);
	if (!pDoor)
	{
		return false;
	}
	for (int32 i = 0; i < pDoor->GetPartCount(); i++)
	{
		if (pDoor->GetDoorState() != EDoorState::DS_CLOSE)
		{
			return false;
		}
	}
	if (pDoor->bCanChairLock && pActor && pDoor->CheckFront(pActor->GetActorLocation()))
	{
		SetDoor(pDoor);
		pDoor->SetBlockChair(this);
		return true;
	}
	return false;
}

void AChair::OnTransformCheck(int32 Index, bool* pResult)
{
	if (pResult)
	{
		*pResult = Door == trueDoor[Index];
	}
}

void AChair::OnTransformSave(int32 Index)
{
	trueDoor[Index] = Door;
}

void AChair::OnTransformSet(int32 Index, bool bInstant)
{
	SetDoor(trueDoor[Index]);
}

void AChair::OnWriteState(FArchive& Ar)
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

void AChair::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		FString Name;
		Ar << Name;
		if (Name.Len() > 0)
		{
			trueDoor[i] = Cast<ADoor>(UFlatStatics::FindActor(Name));
			check(trueDoor[i] != NULL);
		}
		else
		{
			trueDoor[i] = nullptr;
		}
	}
}