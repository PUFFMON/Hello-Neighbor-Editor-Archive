// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/RemoveTV.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

ARemoveTV::ARemoveTV()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	RootComponent = StaticMeshComponent;
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteractBeginDelegate.BindUObject(this, &ARemoveTV::OnChangeInteract);
	InteractiveComponent->OnInteractEndDelegate.BindUObject(this, &ARemoveTV::OnChangeInteract);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ARemoveTV::BeginPlay()
{
	Super::BeginPlay();
}

void ARemoveTV::OnChangeInteract(AActor* pInteractMaker)
{
	APawn* pMaker = Cast<APawn>(pInteractMaker);
	if (!pMaker)
	{
		return;
	}
	FCollisionQueryParams params;
	params.AddIgnoredActor(pInteractMaker);
	params.AddIgnoredActor(this);
	FHitResult hit;
	for (TObjectIterator<ATV> it; it; ++it)
	{
		ATV* pTV = *it;
		if (!pTV->IsActorInitialized() || !GetWorld()->LineTraceSingleByChannel(hit, pMaker->GetActorLocation(), pTV->GetCenter(), ECC_PhysicsBody, params) || hit.GetActor() != pTV)
		{
			continue;
		}
		const FVector ToTV = (pTV->GetCenter() - pMaker->GetActorLocation()).GetSafeNormal();
		if (FMath::Abs(RadToDeg(FMath::Acos(pMaker->GetControlRotation().Vector() | ToTV))) < 30.0f)
		{
			pTV->OnAction(pInteractMaker, nullptr);
		}
	}
}
