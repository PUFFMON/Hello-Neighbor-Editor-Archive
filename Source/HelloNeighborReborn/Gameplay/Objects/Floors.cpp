// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Floors.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Elevator.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"

AFloors::AFloors()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	Button1Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button1Component"));
	Button2Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button2Component"));
	Button3Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button3Component"));
	Button4Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button4Component"));
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	for (int32 i = 0; i < 4; ++i)
	{
		UStaticMeshComponent* pButton = GetButtonComponent(i);
		pButton->SetCanEverAffectNavigation(false);
		pButton->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
		pButton->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
		pButton->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	}
	FlatComponent->Type = EFlatType::FT_Movable;
}

void AFloors::BeginPlay()
{
	Super::BeginPlay();
	if (Elevator)
	{
		// The panel hangs on the wall of its elevator.
		FlatComponent->SetMode(EFlatMode::FM_Fixed);
		AttacherComponent->AttachTo(Elevator);
		StaticMeshComponent->SetRelativeLocation(Elevator->PanelDeltaLocation);
		StaticMeshComponent->SetRelativeRotation(Elevator->PanelDeltaRotation);
	}
}

void AFloors::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

UStaticMeshComponent* AFloors::GetButtonComponent(int32 index)
{
	switch (index)
	{
	case 0: return Button1Component;
	case 1: return Button2Component;
	case 2: return Button3Component;
	default: return Button4Component;
	}
}

void AFloors::OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent)
{
	for (int32 i = 0; i < 4; ++i)
	{
		if (GetButtonComponent(i) == SpecialComponent)
		{
			if (Elevator && Elevator->GetElectricComponent()->IsElectricityExists() && !Elevator->IsMoving())
			{
				Elevator->Call(i);
			}
			return;
		}
	}
}
