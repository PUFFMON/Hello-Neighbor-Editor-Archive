// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Nailpuller.h"
#include "Framework/Util.h"
#include "Gameplay/Objects/Nail.h"
#include "Gameplay/Objects/Window.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

ANailpuller::ANailpuller()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
	RootComponent = StaticMeshComponent;
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	ApplyComponent = CreateDefaultSubobject<UApplyComponent>(TEXT("ApplyComponent"));
	ApplyComponent->OnApplyDelegate.BindUObject(this, &ANailpuller::OnApply);
	FlatComponent->Type = EFlatType::FT_Physic;
}

bool ANailpuller::OnApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	if (ANail* pNail = Cast<ANail>(pTarget))
	{
		pNail->Eject();
		return false;
	}
	AWindow* pWindow = Cast<AWindow>(pTarget);
	if (pWindow && pWindow->bBoarded)
	{
		PlaySound(ActionSound, true, true);
		pWindow->SetBoarded(false);
	}
	return false;
}
