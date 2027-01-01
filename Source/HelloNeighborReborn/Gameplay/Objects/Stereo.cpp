// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Stereo.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"

AStereo::AStereo()
{
	switched = false;
	switchBySosed = false;
	soundNotifyTimer = 0.0f;
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	FlatComponent->Type = EFlatType::FT_Physic;
	Radius = 500.0f;
}

void AStereo::BeginPlay()
{
	switched = false;
	Super::BeginPlay();
}

void AStereo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (switched)
	{
		soundNotifyTimer -= DeltaTime;
		if (soundNotifyTimer <= 0.0f)
		{
			soundNotifyTimer += 0.5f;
			PlaySound(Sound, false, !switchBySosed);
		}
	}
}

void AStereo::OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent)
{
	switchBySosed = pActionMaker && pActionMaker->IsA<ASosed>();
	ElectricComponent->SetLocalElectricity(!ElectricComponent->bLocalElectricity);
}

void AStereo::ElectricityOn()
{
	switched = true;
	AudioComponent->SetSound(Sound.Sound);
	AudioComponent->Play();
	soundNotifyTimer = RandFloat(0.5f);
}

void AStereo::ElectricityOff()
{
	switched = false;
	AudioComponent->Stop();
}
