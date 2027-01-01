#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Flashlight.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Objects/Components/FlashlightComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Components/SpotLightComponent.h"

AFlashlight::AFlashlight()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	SpotLightComponent = CreateDefaultSubobject<USpotLightComponent>(TEXT("SpotLightComponent"));
	SpotLightComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	SpotLightComponent->SetVisibility(false);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteract.BindUObject(this, &AFlashlight::OnInteractChanged);
	InteractiveComponent->OnInteractEnd.BindUObject(this, &AFlashlight::OnInteractChanged);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->OnModeChanged.AddUObject(this, &AFlashlight::OnModeChanged);
}

bool AFlashlight::IsOn() const
{
	return InteractiveComponent && InteractiveComponent->bInteract;
}

FVector AFlashlight::GetBeamLocation() const
{
	return SpotLightComponent->GetComponentLocation();
}

void AFlashlight::OnInteractChanged(AActor* pActor)
{
	const bool bBySosed = pActor && pActor->IsA(ASosed::StaticClass());
	PlaySound(IsOn() ? SwitchOnSound : SwitchOffSound, true, !bBySosed, GetActorLocation());
	UpdateLights(FlatComponent->Mode);
}

void AFlashlight::OnModeChanged(EFlatMode OldMode, EFlatMode NewMode)
{
	UpdateLights(NewMode);
}

void AFlashlight::UpdateLights(EFlatMode Mode)
{
	AHuman* pHuman = AHuman::FindHuman();
	UFlashlightComponent* pHand = pHuman ? pHuman->FlashlightComponent : nullptr;
	if (IsOn() && Mode == EFlatMode::FM_HumanHand)
	{
		if (pHand)
		{
			pHand->SetVisibility(true);
		}
		SpotLightComponent->SetVisibility(false);
		StaticMeshComponent->SetHiddenInGame(true);
		return;
	}
	if (pHand)
	{
		pHand->SetVisibility(false);
	}
	SpotLightComponent->SetVisibility(IsOn());
	StaticMeshComponent->SetHiddenInGame(false);
}
