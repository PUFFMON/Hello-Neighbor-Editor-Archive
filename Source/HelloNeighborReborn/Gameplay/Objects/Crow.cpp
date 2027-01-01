// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Crow.h"
#include "Framework/Util.h"
#include "Gameplay/Human/Human.h"

ACrow::ACrow()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Static;
}

void ACrow::BeginPlay()
{
	Super::BeginPlay();
	pHuman = AHuman::FindHuman();
	timer = RandFloat(0.5f);
}

void ACrow::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!pHuman)
	{
		return;
	}
	timer -= DeltaTime;
	if (timer > 0.5f)
	{
		return;
	}
	timer = FMath::Fmod(timer, 0.5f) + 0.5f;
	if (pHuman->IsPointInScreen(GetActorLocation(), this))
	{
		PlaySound(SeeSound, true, true, pHuman->GetActorLocation());
		timer = 3.0f;
	}
}
