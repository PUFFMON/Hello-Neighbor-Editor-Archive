#pragma once

#include "Gameplay/Objects/Electric.h"
#include "Device.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API ADevice : public AElectric
{
	GENERATED_BODY()

public:
	ADevice();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
};
