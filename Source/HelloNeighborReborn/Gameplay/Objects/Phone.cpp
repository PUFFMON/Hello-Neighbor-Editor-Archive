// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Phone.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Handset.h"

APhone::APhone()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Static;
}

void APhone::BeginPlay()
{
	Super::BeginPlay();
}

void APhone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

#if WITH_EDITOR
void APhone::PreEditChange(UProperty* e)
{
	if (e)
	{
		if (e->GetFName() == TEXT("RelationPhone"))
		{
			if (RelationPhone && RelationPhone->RelationPhone == this)
			{
				RelationPhone->RelationPhone = nullptr;
			}
		}
		else if (e->GetFName() == TEXT("Handset"))
		{
			if (Handset && Handset->Phone == this)
			{
				Handset->Phone = nullptr;
			}
		}
	}
	Super::PreEditChange(e);
}

void APhone::PostEditChangeProperty(FPropertyChangedEvent& e)
{
	if (e.Property)
	{
		if (e.Property->GetFName() == TEXT("RelationPhone"))
		{
			if (RelationPhone)
			{
				RelationPhone->RelationPhone = this;
			}
		}
		else if (e.Property->GetFName() == TEXT("Handset"))
		{
			if (Handset)
			{
				Handset->Phone = this;
				Handset->BaseMode();
			}
		}
	}
	Super::PostEditChangeProperty(e);
}
#endif
