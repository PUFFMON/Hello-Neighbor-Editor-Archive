// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Lawnmower.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

ALawnmower::ALawnmower()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	Wheel1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel1"));
	Wheel1->AttachTo(StaticMeshComponent);
	Wheel1->SetCanEverAffectNavigation(false);
	Wheel1->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Wheel1->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	Wheel2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel2"));
	Wheel2->AttachTo(StaticMeshComponent);
	Wheel2->SetCanEverAffectNavigation(false);
	Wheel2->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Wheel2->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	Wheel3 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel3"));
	Wheel3->AttachTo(StaticMeshComponent);
	Wheel3->SetCanEverAffectNavigation(false);
	Wheel3->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Wheel3->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	Wheel4 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel4"));
	Wheel4->AttachTo(StaticMeshComponent);
	Wheel4->SetCanEverAffectNavigation(false);
	Wheel4->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Wheel4->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	Knife = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Knife"));
	Knife->AttachTo(StaticMeshComponent);
	Knife->SetCanEverAffectNavigation(false);
	Knife->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Knife->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->Type = EInteractiveType::IT_Independent;

	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	FlatComponent->Type = EFlatType::FT_Physic;

	// The original also binds two empty functions to InteractiveComponent
	ActionComponent->OnAction.BindUObject(this, &ALawnmower::OnAction);
}

void ALawnmower::OnAction(AActor* User, UPrimitiveComponent* HitComponent)
{
	InteractiveComponent->SetInteract(User, !InteractiveComponent->bInteract);
}

void ALawnmower::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!InteractiveComponent->bInteract)
	{
		return;
	}

	if (FlatComponent->Mode == EFlatMode::FM_Free)
	{
		// Drives as long as it stands upright on the ground
		const FRotator Rotation = GetActorRotation();
		UPrimitiveComponent* Root = GetRootPrimitive();
		const FVector Start = Root->Bounds.Origin;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		FHitResult Hit;
		if (GetWorld()->LineTraceSingleByChannel(Hit, Start, Start - FVector(0.0f, 0.0f, Root->Bounds.BoxExtent.Z * 1.1f), ECC_PhysicsBody, Params)
			&& FMath::Abs(FRotator::NormalizeAxis(Rotation.Pitch)) < 20.0f
			&& FMath::Abs(FRotator::NormalizeAxis(Rotation.Roll)) < 20.0f)
		{
			FVector Velocity = FRotator(Rotation.Pitch, Rotation.Yaw + 90.0f, Rotation.Roll).Vector() * 50.0f;
			Velocity.Z = Root->GetPhysicsLinearVelocity().Z;
			Root->SetPhysicsLinearVelocity(Velocity);
		}
	}

	UStaticMeshComponent* Wheels[4] = { Wheel1, Wheel2, Wheel3, Wheel4 };
	for (int32 i = 0; i < 4; ++i)
	{
		FRotator WheelRotation = Wheels[i]->GetRelativeTransform().Rotator();
		WheelRotation.Roll += (i <= 1 ? 1.0f : -1.0f) * DeltaSeconds * 180.0f;
		Wheels[i]->SetRelativeRotation(WheelRotation);
	}
	FRotator KnifeRotation = Knife->GetRelativeTransform().Rotator();
	KnifeRotation.Yaw += DeltaSeconds * 1440.0f;
	Knife->SetRelativeRotation(KnifeRotation);
}
