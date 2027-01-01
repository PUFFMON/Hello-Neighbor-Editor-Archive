// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Lockpick.h"
#include "Gameplay/Objects/Lock.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

ALockpick::ALockpick()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Sosed, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_Human, ECR_Ignore);

	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	FlatComponent->Type = EFlatType::FT_Physic;

	ApplyComponent->OnApply.BindUObject(this, &ALockpick::OnApply);
}

bool ALockpick::OnApply(AActor* User, AFlatActor* HitActor, UPrimitiveComponent* HitComponent)
{
	ALock* HitLock = Cast<ALock>(HitActor);
	if (HitLock && HitLock->Door && FCString::Stricmp(*Code, *HitLock->Code) == 0)
	{
		HitLock->Unlock();
	}
	// The key stays in the hand
	return false;
}
