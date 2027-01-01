// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Device.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API ADevice : public AElectric
{
	GENERATED_BODY()

public:
	ADevice();

	void OnModeChanged(EFlatMode OldMode, EFlatMode NewMode);
};
