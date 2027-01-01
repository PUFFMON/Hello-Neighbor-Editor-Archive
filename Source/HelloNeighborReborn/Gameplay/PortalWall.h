// APortalWall: size 0x3D8 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "PortalWall.generated.h"

class AHuman;
class APortalCamera;
class UArrowComponent;
class UMaterialInstanceDynamic;
class UTextureRenderTarget2D;

// A wall showing the view behind another wall (ToWall, through an APortalCamera rendering into the wall's material);
// the player walking into it comes out at ToWall
UCLASS()
class HELLONEIGHBORREBORN_API APortalWall : public AStaticMeshActor
{
	GENERATED_BODY()

public:
	APortalWall();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void Destroyed() override;

	// A location in front of this wall moved to the same place in front of ToWall
	FVector TeleportLocation(const FVector& Location);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UArrowComponent* ArrowComponent;   // 0x398

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APortalWall* ToWall;   // 0x3A0

private:
	UPROPERTY()
	UMaterialInstanceDynamic* Material;   // 0x3A8

	UPROPERTY()
	UTextureRenderTarget2D* Texture;   // 0x3B0

	UPROPERTY()
	APortalCamera* Camera;   // 0x3B8

	// From the player's camera rotation to the rotation of the camera behind ToWall
	FRotator m_DeltaRotation;   // 0x3C0

	AHuman* m_pHuman;   // 0x3D0
};
