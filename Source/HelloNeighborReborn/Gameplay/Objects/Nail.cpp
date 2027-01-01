// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Nail.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Board.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"

ANail::ANail()
{
	PrimaryActorTick.bCanEverTick = false;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	FlatComponent->Type = EFlatType::FT_Physic;
	FlatComponent->bIgnorePawns = true;
}

void ANail::Load(const FJsonObject* pJsonObject)
{
	if (!pJsonObject)
	{
		UE_LOG(LogTemp, Error, TEXT("ANail::Load() pJsonObject == nullptr"));
		return;
	}
	Super::Load(pJsonObject);
	FString srBoard;
	JSON::GetJsonValue(pJsonObject, TEXT("Board"), srBoard);
	if (srBoard.IsEmpty())
	{
		SetBoard(nullptr);
	}
}

void ANail::Save(FJsonObject* pJsonObject) const
{
	if (!pJsonObject)
	{
		UE_LOG(LogTemp, Error, TEXT("ANail::Save() pJsonObject == nullptr"));
		return;
	}
	Super::Save(pJsonObject);
	pJsonObject->SetStringField(TEXT("Board"), Board ? Board->GetName() : FString());
}

void ANail::SetBoard(ABoard* pBoard)
{
	Board = pBoard;
	if (pBoard)
	{
		AttacherComponent->AttachTo(pBoard);
		FlatComponent->SetMode(EFlatMode::FM_Hold);
	}
	else
	{
		AttacherComponent->Detach();
		FlatComponent->SetMode(EFlatMode::FM_Free);
	}
}

void ANail::Eject()
{
	if (!Board)
	{
		return;
	}
	bool free = true;
	for (TObjectIterator<ANail> it; it; ++it)
	{
		if (it->IsActorInitialized() && *it != this && it->Board == Board)
		{
			free = false;
			break;
		}
	}
	if (free)
	{
		Board->SetDoor(nullptr);
	}
	SetBoard(nullptr);
	PlaySound(EjectNailSound, true, true);
}

#if WITH_EDITOR
void ANail::PreEditChange(UProperty* e)
{
	if (e && e->GetFName() == TEXT("Board"))
	{
		SetBoard(nullptr);
	}
	Super::PreEditChange(e);
}

void ANail::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property && e.Property->GetFName() == TEXT("Board"))
	{
		SetBoard(Board);
	}
	Super::PostEditChangeProperty(e);
}
#endif
