// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "PortalCamera.generated.h"

class AHuman;
class APortalWall;

UCLASS()
class HELLONEIGHBORREBORN_API APortalCamera : public ASceneCapture2D
{
	GENERATED_BODY()

public:
	APortalCamera();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PortalCamera")
	APortalWall* Wall;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void SetStartRotation(const FRotator& rotator);

private:
	FRotator startRotation;
	AHuman* pHuman;
};
