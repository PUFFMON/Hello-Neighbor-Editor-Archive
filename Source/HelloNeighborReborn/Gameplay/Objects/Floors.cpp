#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Floors.h"
#include "Gameplay/Objects/Components/ActionComponent.h"
#include "Gameplay/Objects/Components/AttacherComponent.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Components/FlatComponent.h"
#include "Gameplay/Objects/Components/HelperComponent.h"
#include "Gameplay/Objects/Elevator.h"

AFloors::AFloors()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Button1Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button1Component"));
	Button1Component->SetCanEverAffectNavigation(false);
	Button1Component->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	Button1Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Button1Component->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Button2Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button2Component"));
	Button2Component->SetCanEverAffectNavigation(false);
	Button2Component->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	Button2Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Button2Component->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Button3Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button3Component"));
	Button3Component->SetCanEverAffectNavigation(false);
	Button3Component->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	Button3Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Button3Component->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Button4Component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Button4Component"));
	Button4Component->SetCanEverAffectNavigation(false);
	Button4Component->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	Button4Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Button4Component->AttachToComponent(StaticMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
	ActionComponent = CreateDefaultSubobject<UActionComponent>(TEXT("ActionComponent"));
	ActionComponent->OnAction.BindUObject(this, &AFloors::OnAction);
	FlatComponent->Type = EFlatType::FT_Movable;
}

void AFloors::BeginPlay()
{
	AFlatActor::BeginPlay();
	StaticMeshComponent->SetRelativeLocation(Elevator->PanelDeltaLocation);
	StaticMeshComponent->SetRelativeRotation(Elevator->PanelDeltaRotation);
	FlatComponent->SetMode(EFlatMode::FM_Fixed);
	AttacherComponent->AttachTo(Elevator);
	HelperComponent->TransformSave(0);
}

void AFloors::Tick(float DeltaSeconds)
{
	AFlatActor::Tick(DeltaSeconds);
}

void AFloors::OnAction(AActor* pActor, UPrimitiveComponent* pComponent)
{
	for (int32 i = 0; i < 4; i++)
	{
		if (GetButton(i) == pComponent)
		{
			if (Elevator)
			{
				if (Elevator->FindComponentByClass<UElectricComponent>()->IsElectricity() && Elevator->m_nArrived != 0)
				{
					Elevator->Call(i);
				}
			}
			return;
		}
	}
}
