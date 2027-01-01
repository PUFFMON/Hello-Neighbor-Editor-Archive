// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Camtrol.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Camera.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

ACamtrol::ACamtrol()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Movable;
}

void ACamtrol::BeginPlay()
{
	Super::BeginPlay();
	Prepare();
}

void ACamtrol::Prepare()
{
	if (OnMaterials.Num() != OffIndexes.Num())
	{
		OnMaterials.SetNumZeroed(OffIndexes.Num());
		for (int32 i = 0; i < OffIndexes.Num(); ++i)
		{
			OnMaterials[i] = StaticMeshComponent->GetMaterial(OffIndexes[i]);
		}
	}
}

void ACamtrol::UpdateMonitors()
{
	Prepare();
	const bool bElectricity = ElectricComponent->IsElectricityExists();
	for (int32 i = 0; i < OffIndexes.Num(); ++i)
	{
		StaticMeshComponent->SetMaterial(OffIndexes[i], bElectricity ? OnMaterials[i] : OffMaterial);
	}
	for (TObjectIterator<ACamera> it; it; ++it)
	{
		if (it->IsActorInitialized())
		{
			it->SetAcceptable(bElectricity);
		}
	}
}

void ACamtrol::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}
