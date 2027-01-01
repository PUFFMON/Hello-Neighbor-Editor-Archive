#pragma once

#include "HNTypes.h"
#include "LocationPoint.generated.h"

class AFlatActor;
class ASosed;

UCLASS()
class HELLONEIGHBORREBORN_API ALocationPoint : public AActor
{
	GENERATED_BODY()

public:
	ALocationPoint();

	virtual bool ScanNoise(FScanResult& Noise, ASosed* pSosed);

	AFlatActor* m_pFlatActor;
	USceneComponent* m_pSceneComponent;
};
