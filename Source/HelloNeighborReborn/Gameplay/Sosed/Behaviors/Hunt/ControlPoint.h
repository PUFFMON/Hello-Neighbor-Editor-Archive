#pragma once

#include "HNTypes.h"
#include "ControlPoint.generated.h"

UCLASS()
class HELLONEIGHBORREBORN_API AControlPoint : public AActor
{
	GENERATED_BODY()

public:
	AControlPoint();

	virtual void BeginPlay() override;

	EControlPointState m_eState;
};