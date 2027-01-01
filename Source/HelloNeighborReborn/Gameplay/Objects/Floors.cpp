// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Floors.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Elevator.h"
#include "Gameplay/Objects/Components/ActionComponent.h"

AFloors::AFloors()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	Button1Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button1Component"));
	Button1Component->SetCanEverAffectNavigation(false);
	Button1Component->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Button1Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Button1Component->AttachTo(StaticMeshComponent);

	Button2Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button2Component"));
	Button2Component->SetCanEverAffectNavigation(false);
	Button2Component->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Button2Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Button2Component->AttachTo(StaticMeshComponent);

	Button3Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button3Component"));
	Button3Component->SetCanEverAffectNavigation(false);
	Button3Component->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Button3Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Button3Component->AttachTo(StaticMeshComponent);

	Button4Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button4Component"));
	Button4Component->SetCanEverAffectNavigation(false);
	Button4Component->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	Button4Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Button4Component->AttachTo(StaticMeshComponent);

	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	FlatComponent->Type = EFlatType::FT_Movable;

	ActionComponent->OnAction.BindUObject(this, &AFloors::OnAction);
}

void AFloors::BeginPlay()
{
	Super::BeginPlay();

	if (Elevator)
	{
		FlatComponent->SetMode(EFlatMode::FM_Attached);
		RootComponent->SetRelativeLocation(Elevator->PanelDeltaLocation);
		RootComponent->SetRelativeRotation(Elevator->PanelDeltaRotation);
		RootComponent->AttachTo(Elevator->GetRootPrimitive(), NAME_None, EAttachLocation::KeepRelativeOffset);
		HelperComponent->SaveState(0);
	}
}

void AFloors::OnAction(AActor* User, UPrimitiveComponent* HitComponent)
{
	const UPrimitiveComponent* Buttons[4] = { Button1Component, Button2Component, Button3Component, Button4Component };
	for (int32 i = 0; i < 4; ++i)
	{
		if (HitComponent == Buttons[i])
		{
			if (Elevator && Elevator->ElectricComponent->IsPowered())
			{
				Elevator->MoveTo(i);
			}
			return;
		}
	}
}
