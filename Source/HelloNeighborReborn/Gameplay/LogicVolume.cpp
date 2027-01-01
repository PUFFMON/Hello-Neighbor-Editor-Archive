#include "HelloNeighborReborn.h"
#include "Gameplay/LogicVolume.h"

ALogicVolume::ALogicVolume()
{
	Cast<UPrimitiveComponent>(RootComponent)->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

bool ALogicVolume::Check(EVolumeType Type, const FVector& Location)
{
	for (TGameObjectIterator<ALogicVolume> It; It; ++It)
	{
		ALogicVolume* pVolume = *It;
		if (pVolume->IsActorInitialized() && pVolume->Type == Type && pVolume->GetRootComponent()->Bounds.GetBox().IsInside(Location))
		{
			return true;
		}
	}
	return false;
}

bool ALogicVolume::Check(EVolumeType Type, AActor* pActor)
{
	return Check(Type, pActor->GetRootComponent()->Bounds.GetBox().GetCenter());
}
