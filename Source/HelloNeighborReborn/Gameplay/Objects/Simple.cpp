// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Simple.h"
#include "Framework/Util.h"

ASimple::ASimple()
{
	Class = nullptr;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
}

void ASimple::BeginPlay()
{
	Super::BeginPlay();
	// The player walks through small things.
	const FVector size = GetPrimitiveComponent()->Bounds.GetBox().GetSize();
	int32 incorrects = 0;
	for (int32 i = 0; i < 3; ++i)
	{
		if (size[i] > 30.0f)
		{
			++incorrects;
		}
	}
	if (incorrects < 2)
	{
		StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	}
}

void ASimple::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
