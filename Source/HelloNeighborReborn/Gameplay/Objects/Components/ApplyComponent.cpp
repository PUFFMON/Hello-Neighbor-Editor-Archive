// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/ApplyComponent.h"
#include "Framework/Util.h"

UApplyComponent::UApplyComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UApplyComponent::MakeApply(AActor* pApplyMaker, AFlatActor* pTarget, UPrimitiveComponent* pComponent)
{
	m_bApplyResult = false;
	if (OnApply.IsBound())
	{
		OnApply.Broadcast(pApplyMaker, pTarget, pComponent);
	}
	if (OnApplyDelegate.IsBound())
	{
		return OnApplyDelegate.Execute(pApplyMaker, pTarget, pComponent);
	}
	return m_bApplyResult;
}
