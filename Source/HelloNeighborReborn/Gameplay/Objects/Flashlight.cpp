// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Flashlight.h"
#include "Gameplay/Human/FlashlightComponent.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

AFlashlight::AFlashlight()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);

	SpotlightComponent = CreateDefaultSubobject<USpotLightComponent>(TEXT("SpotlightComponent"));
	SpotlightComponent->AttachTo(StaticMeshComponent);
	SpotlightComponent->SetVisibility(false);

	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;


	InteractiveComponent->OnInteractOn.BindUObject(this, &AFlashlight::OnInteract);
	InteractiveComponent->OnInteractOff.BindUObject(this, &AFlashlight::OnInteract);
	FlatComponent->OnModeChanged.AddUObject(this, &AFlashlight::OnModeChanged);
}

void AFlashlight::BeginPlay()
{
	Super::BeginPlay();
	Human = AHuman::Get();
}

void AFlashlight::OnInteract(AActor* User)
{
	OnModeChanged(FlatComponent->Mode, FlatComponent->Mode);
}

void AFlashlight::OnModeChanged(EFlatMode OldMode, EFlatMode NewMode)
{
	// In the hand, the light comes from the player instead of from the flashlight
	const bool bOn = InteractiveComponent->bInteract;
	const bool bInHand = NewMode == EFlatMode::FM_HandleHuman;

	if (Human)
	{
		Human->FlashlightComponent->SetVisibility(bOn && bInHand);
	}
	SpotlightComponent->SetVisibility(bOn && !bInHand);
	StaticMeshComponent->SetCastShadow(!(bOn && bInHand));
}
