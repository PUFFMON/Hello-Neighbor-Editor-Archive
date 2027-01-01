#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Chair.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"

AChair::AChair()
	: m_pDoor(nullptr)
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
	trueDoor[0] = m_pDoor;
}

// Into the inventory: off the door
void AChair::GoToInventory(AHuman* pHuman)
{
	if (m_pDoor)
	{
		m_pDoor->SetBlockChair(nullptr);
	}
}

void AChair::SetDoor(ADoor* pDoor)
{
	if (!pDoor)
	{
		if (m_pDoor && (FlatComponent->Mode < EFlatMode::FM_HumanHand || FlatComponent->Mode > EFlatMode::FM_Inventory))
		{
			FlatComponent->SetMode(EFlatMode::FM_Free);
		}
	}
	else if (!m_pDoor)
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
	m_pDoor = pDoor;
}

bool AChair::OnApply(AActor* pActor, AFlatActor* pFlat, UPrimitiveComponent* pComponent)
{
	ADoor* pDoor = Cast<ADoor>(pFlat);
	if (pDoor && pDoor->GetDoorState() == EDoorState::DS_CLOSE && pDoor->CheckFront(pActor->GetActorLocation()))
	{
		pDoor->SetBlockChair(this);
		return true;
	}
	return false;
}

void AChair::OnTransformCheck(int32 Index, bool* pResult)
{
	if (pResult)
	{
		*pResult = m_pDoor == trueDoor[Index];
	}
}

void AChair::OnTransformSave(int32 Index)
{
	trueDoor[Index] = m_pDoor;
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