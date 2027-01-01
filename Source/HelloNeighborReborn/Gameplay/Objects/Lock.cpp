#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Lock.h"
#include "Framework/FlatStatics.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"

ALock::ALock()
{
	PrimaryActorTick.bCanEverTick = false;
	Door = nullptr;
	m_SavedDoors[0] = m_SavedDoors[1] = nullptr;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	RootComponent = StaticMeshComponent;
	HelperComponent->OnTransformSave.AddUObject(this, &ALock::OnTransformSave);
	HelperComponent->OnTransformSet.AddUObject(this, &ALock::OnTransformSet);
	HelperComponent->OnTransformCheck.AddUObject(this, &ALock::OnTransformCheck);
	HelperComponent->OnWriteState.AddUObject(this, &ALock::OnWriteState);
	HelperComponent->OnReadState.AddUObject(this, &ALock::OnReadState);
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->bIgnorePawns = true;
}

void ALock::BeginPlay()
{
	Super::BeginPlay();
	NormalMaterials.Empty();
	for (const FSwapMaterial& Swap : OpenMaterials)
	{
		NormalMaterials.Add(StaticMeshComponent->GetMaterial(Swap.Index));
	}
	m_SavedDoors[0] = Door;
	SetDoor(Door);
}

void ALock::UpdateMaterials()
{
	for (int32 i = 0; i < OpenMaterials.Num(); i++)
	{
		StaticMeshComponent->SetMaterial(OpenMaterials[i].Index, Door ? (NormalMaterials.IsValidIndex(i) ? NormalMaterials[i] : nullptr) : OpenMaterials[i].Material);
	}
}

void ALock::SetDoor(ADoor* pDoor)
{
	if (pDoor)
	{
		AttacherComponent->AttachTo(pDoor);
		FlatComponent->SetMode(EFlatMode::FM_Hold);
	}
	else
	{
		AttacherComponent->AttachTo(nullptr);
		FlatComponent->SetMode(EFlatMode::FM_Free);
	}
	Door = pDoor;
	UpdateMaterials();
}

void ALock::Open()
{
	SetDoor(nullptr);
	PlaySound(OpenSound, true, true, GetCenter());
}

void ALock::OnTransformCheck(int32 Index, bool* pResult)
{
	if (pResult)
	{
		*pResult = Door == m_SavedDoors[Index];
	}
}

void ALock::OnTransformSave(int32 Index)
{
	m_SavedDoors[Index] = Door;
}

void ALock::OnTransformSet(int32 Index, bool bInstant)
{
	SetDoor(m_SavedDoors[Index]);
}

void ALock::OnWriteState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		FString Name;
		if (m_SavedDoors[i])
		{
			Name = m_SavedDoors[i]->GetName();
		}
		Ar << Name;
	}
}

void ALock::OnReadState(FArchive& Ar)
{
	for (int32 i = 0; i < 2; i++)
	{
		FString Name;
		Ar << Name;
		if (Name.Len() > 0)
		{
			m_SavedDoors[i] = Cast<ADoor>(UFlatStatics::FindActor(Name));
		}
	}
}
