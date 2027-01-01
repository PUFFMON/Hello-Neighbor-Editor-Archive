// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Lock.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Door.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"

ALock::ALock()
{
	PrimaryActorTick.bCanEverTick = false;
	m_bOpen = true;
	m_pSetEditorDoor = nullptr;
	m_pDoor = nullptr;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->bIgnorePawns = true;
}

void ALock::BeginPlay()
{
	Super::BeginPlay();
	if (m_pSetEditorDoor)
	{
		SetDoor(m_pSetEditorDoor);
	}
}

void ALock::SetDoor(ADoor* pDoor)
{
	if (pDoor)
	{
		AttacherComponent->AttachTo(pDoor);
		FlatComponent->SetMode(EFlatMode::FM_Hold);
		if (!m_pDoor)
		{
			pDoor->SetLock(true);
		}
		else if (pDoor != m_pDoor)
		{
			pDoor->SetLock(true);
			m_pDoor->SetLock(false);
		}
	}
	else
	{
		AttacherComponent->Detach();
		FlatComponent->SetMode(EFlatMode::FM_Free);
		if (m_pDoor)
		{
			m_pDoor->SetLock(false);
		}
	}
	m_pDoor = pDoor;
	m_bOpen = pDoor == nullptr;
	OnChange(m_bOpen);
}

void ALock::Open()
{
	SetDoor(nullptr);
	PlaySound(OpenSound, true, true);
}

#if WITH_EDITOR
void ALock::PreEditChange(UProperty* e)
{
	if (e && e->GetFName() == TEXT("m_pSetEditorDoor"))
	{
		SetDoor(nullptr);
	}
	Super::PreEditChange(e);
}

void ALock::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property && e.Property->GetFName() == TEXT("m_pSetEditorDoor"))
	{
		SetDoor(m_pSetEditorDoor);
	}
	Super::PostEditChangeProperty(e);
}
#endif
