// AFootPrint: size 0x390 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/LocationPoint.h"
#include "FootPrint.generated.h"

// A footprint a character left walking out of flour (AFlour): the flour changing shows the Neighbor the footprint
UCLASS()
class HELLONEIGHBORREBORN_API AFootPrint : public ALocationPoint
{
	GENERATED_BODY()

public:
	virtual bool ScanNoise(FScanResult& Noise, ASosed* pSosed) override;
};
