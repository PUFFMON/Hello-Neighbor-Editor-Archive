// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Camtrol.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Camera.h"

ACamtrol::ACamtrol()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Movable;

	ElectricComponent->OnSetOn.BindUObject(this, &ACamtrol::OnElectric);
	ElectricComponent->OnSetOff.BindUObject(this, &ACamtrol::OnElectric);
}

void ACamtrol::BeginPlay()
{
	Super::BeginPlay();

	SaveMaterials();
}

void ACamtrol::SaveMaterials()
{
	if (OnMaterials.Num() != OffIndexes.Num())
	{
		OnMaterials.SetNum(OffIndexes.Num());
		for (int32 i = 0; i < OffIndexes.Num(); ++i)
		{
			OnMaterials[i] = StaticMeshComponent->GetMaterial(OffIndexes[i]);
		}
	}
}

void ACamtrol::OnElectric()
{
	SaveMaterials();

	const bool bPowered = ElectricComponent->IsPowered();
	for (int32 i = 0; i < OffIndexes.Num(); ++i)
	{
		StaticMeshComponent->SetMaterial(OffIndexes[i], bPowered ? OnMaterials[i] : OffMaterial);
	}
	for (TObjectIterator<ACamera> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			It->bCamtrolOn = bPowered;
			It->UpdateMaterial();
		}
	}
}
