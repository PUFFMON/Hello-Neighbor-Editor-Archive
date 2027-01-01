// ALocationPoint: size 0x390 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "LocationPoint.generated.h"

class AFlatActor;
class ASosed;

// Where the Neighbor last heard an object: an object moving away from its point makes a noise
UCLASS()
class HELLONEIGHBORREBORN_API ALocationPoint : public AActor
{
	GENERATED_BODY()

public:
	ALocationPoint();

	// The noise of the object (it moved more than 50 units away from the point, in the Neighbor's house); the point
	// follows the object
	virtual bool ScanNoise(FScanResult& Noise, ASosed* pSosed);

	AFlatActor* m_pFlatActor;   // 0x380
	USceneComponent* m_pSceneComponent;   // 0x388
};
