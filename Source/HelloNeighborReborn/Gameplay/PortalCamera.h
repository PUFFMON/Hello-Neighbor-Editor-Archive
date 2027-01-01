// APortalCamera: size 0x3C0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "PortalCamera.generated.h"

class AHuman;
class APortalWall;

// Renders the view through a portal wall (APortalWall spawns it near the player): follows the player's camera, moved
// to the wall the portal leads to (Wall->ToWall)
UCLASS()
class HELLONEIGHBORREBORN_API APortalCamera : public ASceneCapture2D
{
	GENERATED_BODY()

public:
	APortalCamera();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APortalWall* Wall;   // 0x3A0

	// Added to the player's camera rotation (copied from the wall)
	FRotator m_DeltaRotation;   // 0x3A8

	AHuman* m_pHuman;   // 0x3B8
};
