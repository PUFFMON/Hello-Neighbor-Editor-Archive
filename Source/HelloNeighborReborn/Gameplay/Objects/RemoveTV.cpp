#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/RemoveTV.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"
#include "Gameplay/Sosed/Sosed.h"

ARemoveTV::ARemoveTV()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Ignore);
	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->OnInteract.BindUObject(this, &ARemoveTV::OnChangeInteract);
	InteractiveComponent->OnInteractEnd.BindUObject(this, &ARemoveTV::OnChangeInteract);
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;
}

void ARemoveTV::BeginPlay()
{
	Super::BeginPlay();
}

void ARemoveTV::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void ARemoveTV::OnChangeInteract(AActor* pActor)
{
	if (!pActor->GetClass()->IsChildOf<AHuman>() && !pActor->GetClass()->IsChildOf<ASosed>())
	{
		return;
	}
	APawn* pPawn = Cast<APawn>(pActor);
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(pPawn);
	Params.AddIgnoredActor(this);
	FHitResult Hit;
	for (TGameObjectIterator<ATV> It; It; ++It)
	{
		if (It->IsActorInitialized())
		{
			if (GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), It->GetActorLocation(), ECC_PhysicsBody, Params) && Hit.GetActor() == *It)
			{
				FVector Direction = (It->GetActorLocation() - GetActorLocation()).GetSafeNormal();
				if (FMath::Abs(FMath::Acos(Direction | pPawn->GetControlRotation().Vector()) * 180.0f / PI) < 30.0f)
				{
					if (It->GetElectricComponent()->IsGenerator())
					{
						It->GetElectricComponent()->m_bEnabled = !It->GetElectricComponent()->m_bEnabled;
					}
				}
			}
		}
	}
}
