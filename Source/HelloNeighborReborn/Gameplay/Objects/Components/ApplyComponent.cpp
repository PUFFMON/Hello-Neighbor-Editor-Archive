#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"

UApplyComponent::UApplyComponent()
{
	bWantsBeginPlay = true;
	PrimaryComponentTick.bCanEverTick = false;
}

bool UApplyComponent::MakeApply(AActor* pActor, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	if (OnApply.IsBound())
	{
		return OnApply.Execute(pActor, pTarget, pComponent);
	}
	return false;
}