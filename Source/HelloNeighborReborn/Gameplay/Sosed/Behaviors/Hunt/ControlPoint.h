// AControlPoint: size 0x390 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "ControlPoint.generated.h"

// A place the hunting Neighbor checks
UCLASS()
class HELLONEIGHBORREBORN_API AControlPoint : public AActor
{
	GENERATED_BODY()

public:
	AControlPoint();

	virtual void BeginPlay() override;

	EControlPointState m_eState;   // 0x388

};