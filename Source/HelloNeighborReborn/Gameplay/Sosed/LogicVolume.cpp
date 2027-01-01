// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Sosed/LogicVolume.h"

ALogicVolume::ALogicVolume()
{
	if (UPrimitiveComponent* pComponent = Cast<UPrimitiveComponent>(RootComponent))
	{
		pComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

bool ALogicVolume::Check(EVolumeType type, const FVector& location)
{
	for (TObjectIterator<ALogicVolume> it; it; ++it)
	{
		if (it->IsActorInitialized() && it->Type == type && it->EncompassesPoint(location))
		{
			return true;
		}
	}
	return false;
}

bool ALogicVolume::Check(EVolumeType type, AActor* pActor)
{
	return Check(type, pActor->GetRootComponent()->Bounds.Origin);
}
