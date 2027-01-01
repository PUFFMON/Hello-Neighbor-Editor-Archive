// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Shovel.h"
#include "Gameplay/Objects/Grave.h"
#include "Gameplay/Human/Human.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

AShovel::AShovel()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);
	RootComponent = StaticMeshComponent;

	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	FlatComponent->Type = EFlatType::FT_Physic;

	ApplyComponent->OnApply.BindUObject(this, &AShovel::OnApply);
}

bool AShovel::OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent)
{
	AGrave* HitGrave = Cast<AGrave>(HitActor);
	if (User && User->IsA(AHuman::StaticClass()) && HitGrave && HitComponent == HitGrave->Soil)
	{
		HitGrave->Dig();
	}
	return false;
}
