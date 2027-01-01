// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Flashlight.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Components/SpotComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

AFlashlight::AFlashlight()
{
	m_eState = ETumblerState::TUMBLER_OFF;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	SpotComponent = CreateDefaultSubobject<USpotComponent>(TEXT("SpotComponent"));
	SpotComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	SpotComponent->SetVisibility(m_eState == ETumblerState::TUMBLER_ON);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteractBeginDelegate.BindUObject(this, &AFlashlight::OnInteractChange);
	InteractiveComponent->OnInteractEndDelegate.BindUObject(this, &AFlashlight::OnInteractChange);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;
	m_LightPoint.SetNum(3);
}

void AFlashlight::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (m_eState != ETumblerState::TUMBLER_ON)
	{
		return;
	}
	// Points along the light, for the neighbor to notice.
	FCollisionQueryParams CollisionParms;
	CollisionParms.AddIgnoredActor(this);
	const FVector vStartPoint = SpotComponent->GetComponentLocation();
	FVector vEndPoint = vStartPoint + SpotComponent->GetComponentRotation().Vector() * SpotComponent->AttenuationRadius;
	FHitResult hit;
	if (GetWorld()->LineTraceSingleByChannel(hit, vStartPoint, vEndPoint, ECC_PhysicsBody, CollisionParms))
	{
		vEndPoint = hit.ImpactPoint;
	}
	for (int32 i = 0; i < m_LightPoint.Num(); ++i)
	{
		m_LightPoint[i] = FMath::Lerp(vStartPoint, vEndPoint, (float)(i + 1) / m_LightPoint.Num());
	}
}

void AFlashlight::OnInteractChange(AActor* pInteractMaker)
{
	Super::OnAction(pInteractMaker, nullptr);
}
