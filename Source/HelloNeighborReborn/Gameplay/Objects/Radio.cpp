// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Radio.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

ARadio::ARadio()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));

	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->AttachTo(StaticMeshComponent);

	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;

	ActionComponent->OnAction.BindUObject(this, &ARadio::OnAction);
	InteractiveComponent->OnInteractOn.BindUObject(this, &ARadio::OnInteract);
	InteractiveComponent->OnInteractOff.BindUObject(this, &ARadio::OnInteract);
}

void ARadio::BeginPlay()
{
	Super::BeginPlay();

	AudioComponent->SetSound(Sound.Sound);
}

void ARadio::OnAction(AActor* User, UPrimitiveComponent* HitComponent)
{
	InteractiveComponent->SetInteract(User, !InteractiveComponent->bInteract);
}

void ARadio::OnInteract(AActor* User)
{
	bBySosed = User && User->IsA(ASosed::StaticClass());
	if (InteractiveComponent->bInteract)
	{
		AudioComponent->Play();
		SoundTime = FMath::FRand() * 0.5f;
	}
	else
	{
		AudioComponent->Stop();
	}
}

void ARadio::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (InteractiveComponent->bInteract && !bBySosed)
	{
		SoundTime += DeltaSeconds;
		if (SoundTime >= 1.0f)
		{
			PlayItemSound(this, Sound, false, true);
			SoundTime = 0.0f;
		}
	}
}
