// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "SpotComponent.generated.h"

class ACharacter;

UCLASS(ClassGroup = (Custom), hidecategories = (Object, LightShafts, Trigger, Activation, "Components|Activation", Physics, PhysicsVolume), meta = (BlueprintSpawnableComponent))
class HELLONEIGHBORREBORN_API USpotComponent : public USpotLightComponent
{
	GENERATED_BODY()

public:
	USpotComponent(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
	{
	}

	bool IsCharacterIlluminated(ACharacter* pCharacter) const;
};
