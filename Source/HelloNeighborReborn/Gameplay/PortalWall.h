#pragma once

#include "HNTypes.h"
#include "PortalWall.generated.h"

class AHuman;
class APortalCamera;
class UArrowComponent;
class UMaterialInstanceDynamic;
class UTextureRenderTarget2D;

UCLASS()
class HELLONEIGHBORREBORN_API APortalWall : public AStaticMeshActor
{
	GENERATED_BODY()

public:
	APortalWall();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void Destroyed() override;

	FVector TeleportLocation(const FVector& Location);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UArrowComponent* ArrowComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APortalWall* ToWall;

private:
	UPROPERTY()
	UMaterialInstanceDynamic* Material;

	UPROPERTY()
	UTextureRenderTarget2D* Texture;

	UPROPERTY()
	APortalCamera* Camera;

	FRotator m_DeltaRotation;

	AHuman* m_pHuman;
};
