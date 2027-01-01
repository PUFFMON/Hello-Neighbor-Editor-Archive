// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/BoardMagnet.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/PuzzleSchool/SchoolBoard.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

ABoardMagnet::ABoardMagnet()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);

	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	FlatComponent->Type = EFlatType::FT_Physic;

	ApplyComponent->OnApply.BindUObject(this, &ABoardMagnet::OnApply);
}

bool ABoardMagnet::OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent)
{
	AHuman* Human = Cast<AHuman>(User);
	if (!Human)
	{
		return false;
	}

	// Sticks to the school board where the player looks
	FVector Eyes;
	FRotator Look;
	const AController* Controller = Human->GetController();
	Controller->GetActorEyesViewPoint(Eyes, Look);
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Human);
	Params.AddIgnoredActor(this);
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, Eyes, Eyes + Look.Vector() * Human->PassiveDistance, ECC_PhysicsBody, Params)
		&& Hit.GetActor() && Hit.GetActor()->IsA(ASchoolBoard::StaticClass()))
	{
		const FRotator Rotation = Hit.ImpactNormal.Rotation();
		SetActorRotation(FRotator(Rotation.Pitch, Rotation.Yaw - 90.0f, Rotation.Roll + 90.0f));
		SetActorLocation(Hit.ImpactPoint - Hit.ImpactNormal * 3.0f);
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
		return true;
	}
	return false;
}
