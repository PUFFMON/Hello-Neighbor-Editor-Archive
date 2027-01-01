#pragma once

#include "HNTypes.h"
#include "PortalCamera.generated.h"

class AHuman;
class APortalWall;

UCLASS()
class HELLONEIGHBORREBORN_API APortalCamera : public ASceneCapture2D
{
	GENERATED_BODY()

public:
	APortalCamera();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APortalWall* Wall;

	FRotator m_DeltaRotation;

	AHuman* m_pHuman;
};
