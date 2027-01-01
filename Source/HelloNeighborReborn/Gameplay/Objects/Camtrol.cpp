#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Camtrol.h"
#include "Gameplay/Objects/Camera.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"

ACamtrol::ACamtrol()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Movable;
}

void ACamtrol::BeginPlay()
{
	AFlatActor::BeginPlay();
	Prepare();
}

void ACamtrol::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
}

void ACamtrol::Prepare()
{
	if (OnMaterials.Num() != OffIndexes.Num())
	{
		OnMaterials.SetNum(OffIndexes.Num());
		for (int32 i = 0; i < OffIndexes.Num(); i++)
		{
			OnMaterials[i] = StaticMeshComponent->GetMaterial(OffIndexes[i]);
		}
	}
}

void ACamtrol::UpdateState()
{
	Prepare();
	if (!ElectricComponent->m_bEnabled || !ElectricComponent->IsGenerator())
	{
		for (int32 i = 0; i < OffIndexes.Num(); i++)
		{
			StaticMeshComponent->SetMaterial(OffIndexes[i], OffMaterial);
		}
	}
	else
	{
		for (int32 i = 0; i < OffIndexes.Num(); i++)
		{
			StaticMeshComponent->SetMaterial(OffIndexes[i], OnMaterials[i]);
		}
	}
	for (TGameObjectIterator<ACamera> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			It->m_bPowered = ElectricComponent->m_bEnabled && ElectricComponent->IsGenerator();
			It->UpdateState();
		}
	}
}