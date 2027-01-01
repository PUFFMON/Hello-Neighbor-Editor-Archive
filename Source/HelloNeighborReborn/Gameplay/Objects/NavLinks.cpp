// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/NavLinks.h"
#include "AI/Navigation/NavLinkProxy.h"

ANavLinkProxy* NavLinks::Spawn(AActor* Owner, USceneComponent* Parent, const FVector& Location)
{
	ANavLinkProxy* Link = Owner->GetWorld()->SpawnActor<ANavLinkProxy>();
	Link->GetRootComponent()->AttachTo(Parent, NAME_None, EAttachLocation::KeepRelativeOffset);
	Link->SetActorRelativeLocation(Parent->ComponentToWorld.InverseTransformPosition(Location));
	return Link;
}

void NavLinks::DestroyAll(TArray<ANavLinkProxy*>& Links)
{
	for (ANavLinkProxy* Link : Links)
	{
		Link->Destroy();
	}
	Links.Empty();
}

void NavLinks::DestroyValid(TArray<ANavLinkProxy*>& Links)
{
	for (ANavLinkProxy* Link : Links)
	{
		if (Link->IsValidLowLevel() && !Link->IsPendingKill())
		{
			Link->Destroy();
		}
	}
	Links.Empty();
}
