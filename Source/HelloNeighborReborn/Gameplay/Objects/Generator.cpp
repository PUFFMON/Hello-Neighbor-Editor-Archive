// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Generator.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

AGenerator::AGenerator()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	FlatComponent->Type = EFlatType::FT_Static;
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

void AGenerator::BeginPlay()
{
	Super::BeginPlay();
	working = false;
}

void AGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (working)
	{
		timer -= DeltaTime;
		if (timer <= 0.0f)
		{
			timer = FMath::Fmod(timer, 0.5f) + 0.5f;
		}
	}
}

void AGenerator::ElectricityOn()
{
	AudioComponent->SetSound(LoopSound.Sound);
	AudioComponent->Play();
	working = true;
	timer = RandFloat(0.5f);
}

void AGenerator::ElectricityOff()
{
	AudioComponent->Stop();
	working = false;
}
