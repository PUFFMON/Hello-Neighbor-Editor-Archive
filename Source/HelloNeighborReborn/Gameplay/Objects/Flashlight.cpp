#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Flashlight.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

AFlashlight::AFlashlight()
{
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	SpotlightComponent = CreateDefaultSubobject<USpotLightComponent>(TEXT("SpotlightComponent"));
	SpotlightComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	SpotlightComponent->SetVisibility(false);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteract.BindUObject(this, &AFlashlight::OnInteractChanged);
	InteractiveComponent->OnInteractEnd.BindUObject(this, &AFlashlight::OnInteractChanged);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;
	SetTumblerState(ETumblerState::TUMBLER_OFF);
	m_Points.SetNum(3);
}

void AFlashlight::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (m_eState == ETumblerState::TUMBLER_ON)
	{
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		const FVector vStart = SpotlightComponent->GetComponentLocation();
		const FVector vDirection = SpotlightComponent->GetComponentRotation().Vector();
		FVector vEnd = vStart + vDirection * SpotlightComponent->AttenuationRadius;
		FHitResult Hit;
		if (GetWorld()->LineTraceSingleByChannel(Hit, vStart, vEnd, ECC_PhysicsBody, Params))
		{
			vEnd = Hit.ImpactPoint;
		}
		for (int32 i = 0; i < m_Points.Num(); i++)
		{
			m_Points[i] = vStart + vDirection * ((float)(i + 1) * (vStart - vEnd).Size() * (1.0f / (float)m_Points.Num()));
		}
	}
}

void AFlashlight::OnInteractChanged(AActor* pActor)
{
	m_bByHuman = Cast<AHuman>(pActor) != nullptr;
	OnEventAction(pActor, nullptr);
}