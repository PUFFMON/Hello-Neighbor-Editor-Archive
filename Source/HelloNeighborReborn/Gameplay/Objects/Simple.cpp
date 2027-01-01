#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Simple.h"

ASimple::ASimple()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
}

void ASimple::BeginPlay()
{
	Super::BeginPlay();
	FVector Size = GetPrimitiveComponent()->Bounds.GetBox().GetSize();
	int32 nBigSides = 0;
	for (int32 i = 0; i < 3; i++)
	{
		if (Size[i] > 30.0f)
		{
			nBigSides++;
		}
	}
	if (nBigSides < 2)
	{
		StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	}
}

void ASimple::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}
