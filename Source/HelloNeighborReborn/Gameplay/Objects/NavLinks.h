// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

class ANavLinkProxy;

/** Links for the neighbour's path finding that doors, windows and elevators make while playing. */
namespace NavLinks
{
	/** New link at this place, fixed to the component. */
	ANavLinkProxy* Spawn(AActor* Owner, USceneComponent* Parent, const FVector& Location);

	void DestroyAll(TArray<ANavLinkProxy*>& Links);

	/** For BeginDestroy: some of the links can be gone already. */
	void DestroyValid(TArray<ANavLinkProxy*>& Links);
}
