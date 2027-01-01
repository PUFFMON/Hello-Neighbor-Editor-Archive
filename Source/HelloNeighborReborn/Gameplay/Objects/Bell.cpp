// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Bell.h"
#include "Gameplay/Objects/Components/ElectricComponent.h"
#include "Gameplay/Objects/Grave.h"
#include "Gameplay/Objects/Mechanic.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

ABell::ABell()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);

	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	FlatComponent->Type = EFlatType::FT_Physic;

	ApplyComponent->OnApply.BindUObject(this, &ABell::OnApply);
}

bool ABell::OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent)
{
	AGrave* HitGrave = Cast<AGrave>(HitActor);
	if (!User || !User->IsA(AHuman::StaticClass()) || !HitGrave || HitComponent != HitGrave->ActionBox)
	{
		return false;
	}

	// Hang the bell on the grave; this moves the mechanic that belongs to it
	PlaceOn(HitGrave, DeltaLocation, DeltaRotation, true);
	FlatComponent->SetMode(EFlatMode::FM_Hold);
	UElectricComponent* Mechanic = UElectricComponent::Find(HitGrave->LinkMechanic);
	if (Mechanic)
	{
		Mechanic->bGenerator = true;
		Mechanic->bLocalElectricity = true;
		Mechanic->Update();
	}
	return true;
}
