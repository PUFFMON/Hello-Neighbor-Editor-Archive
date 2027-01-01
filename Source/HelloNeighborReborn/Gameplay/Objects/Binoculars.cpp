// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Binoculars.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

ABinoculars::ABinoculars()
{
	DefaultFOV = 90.0f;

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);
	RootComponent = StaticMeshComponent;

	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;


	InteractiveComponent->OnInteractOn.BindUObject(this, &ABinoculars::OnInteract);
	InteractiveComponent->OnInteractOff.BindUObject(this, &ABinoculars::OnInteract);
	FlatComponent->OnModeChanged.AddUObject(this, &ABinoculars::OnModeChanged);
}

void ABinoculars::BeginPlay()
{
	Super::BeginPlay();

	Human = AHuman::Get();
	APlayerController* PlayerController = Human ? Cast<APlayerController>(Human->GetController()) : nullptr;
	if (PlayerController)
	{
		DefaultFOV = PlayerController->PlayerCameraManager->GetFOVAngle();
	}
}

void ABinoculars::SetZoom(bool bZoom)
{
	if (bZoom)
	{
		Zooming();
	}
	else
	{
		NotZooming();
	}
	bZooming = bZoom;

	APlayerController* PlayerController = Human ? Cast<APlayerController>(Human->GetController()) : nullptr;
	if (PlayerController)
	{
		PlayerController->PlayerCameraManager->SetFOV(bZoom ? BinocularsFOV : DefaultFOV);
	}
}

void ABinoculars::OnInteract(AActor* User)
{
	SetZoom(!bZooming);
}

void ABinoculars::OnModeChanged(EFlatMode OldMode, EFlatMode NewMode)
{
	// Let go while looking through them
	if (OldMode == EFlatMode::FM_HandleHuman && bZooming)
	{
		SetZoom(false);
	}
}
