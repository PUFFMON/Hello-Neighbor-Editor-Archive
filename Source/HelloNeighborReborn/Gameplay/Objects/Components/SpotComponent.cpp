// Rebuilt from Hello Neighbor Alpha 4. Not the original source.

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/SpotComponent.h"

bool USpotComponent::IsCharacterIlluminated(ACharacter* pCharacter) const
{
	if (!pCharacter || !IsVisible() || !AffectsPrimitive(pCharacter->GetCapsuleComponent()))
	{
		return false;
	}
	FHitResult hit;
	FCollisionQueryParams params;
	params.bTraceComplex = true;
	params.AddIgnoredActor(GetOwner());
	params.AddIgnoredActor(pCharacter);
	return !GetWorld()->LineTraceSingleByChannel(hit, GetComponentLocation(), pCharacter->GetActorLocation(), ECC_Visibility, params);
}
