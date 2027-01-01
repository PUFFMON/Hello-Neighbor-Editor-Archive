// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Banana.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Sosed/Sosed.h"
#include "Gameplay/Objects/Components/InteractiveComponent.h"

ABanana::ABanana()
{
	TimeSlipping = 2.0f;

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	FlatComponent->Type = EFlatType::FT_Physic;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);

	InteractiveComponent = CreateDefaultSubobject<UInteractiveComponent>(TEXT("InteractiveComponent"));
	InteractiveComponent->Type = EInteractiveType::IT_Independent;


	InteractiveComponent->OnInteractOn.BindUObject(this, &ABanana::OnInteract);
	InteractiveComponent->OnInteractOff.BindUObject(this, &ABanana::OnInteract);
}

void ABanana::BeginPlay()
{
	Super::BeginPlay();

	StaticMeshComponent->SetStaticMesh(MeshFullBanana);
	bPeel = 0;
	Human = AHuman::Get();
	Neighbour = ASosed::Get();
}

void ABanana::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// The Alpha 1 exe really has no distance check here: with a peel in the level, running is enough to slip.
	if (bPeel && Human && Human->bWantRun)
	{
		Human->SlipOnBanana(TimeSlipping, this);
	}
	else if (bPeel && Neighbour)
	{
		// Every frame, so he does not get up as long as a peel is in the level
		Neighbour->SlipOnBanana(TimeSlipping, this);
	}
}

void ABanana::OnInteract(AActor* User)
{
	if (InteractiveComponent->bInteract
		&& (FlatComponent->Mode == EFlatMode::FM_HandleHuman || FlatComponent->Mode == EFlatMode::FM_HandleSosed))
	{
		StaticMeshComponent->SetStaticMesh(MeshPellBanana);
		bPeel = 1;
	}
}
