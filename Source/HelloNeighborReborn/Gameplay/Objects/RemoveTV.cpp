// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/RemoveTV.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/TV.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

ARemoveTV::ARemoveTV()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);

	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->Type = EInteractiveType::IT_Independent;
	FlatComponent->Type = EFlatType::FT_Physic;

	InteractiveComponent->OnInteractOn.BindUObject(this, &ARemoveTV::OnInteract);
	InteractiveComponent->OnInteractOff.BindUObject(this, &ARemoveTV::OnInteract);
}

void ARemoveTV::OnInteract(AActor* User)
{
	ACharacter* Character = Cast<ACharacter>(User);
	if (!Character || !(User->IsA(AHuman::StaticClass()) || User->IsA(ASosed::StaticClass())))
	{
		return;
	}

	for (TObjectIterator<ATV> It; It; ++It)
	{
		ATV* TV = *It;
		if (!TV->IsActorInitialized() || TV->IsPendingKill())
		{
			continue;
		}

		// The remote needs a free line to the TV, and the user has to look at it
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(User);
		Params.AddIgnoredActor(this);
		FHitResult Hit;
		if (!GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), TV->GetActorLocation(), ECC_PhysicsBody, Params) || Hit.GetActor() != TV)
		{
			continue;
		}
		const FVector ToTV = (TV->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		const float Angle = FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(ToTV, Character->GetControlRotation().Vector())));
		if (Angle < 30.0f && TV->ElectricComponent->HasPower())
		{
			TV->ElectricComponent->bLocalElectricity = !TV->ElectricComponent->bLocalElectricity;
			TV->ElectricComponent->Update();
		}
	}
}
