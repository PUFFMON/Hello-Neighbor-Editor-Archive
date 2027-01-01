// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "PortalWall.generated.h"

class AHuman;
class APortalCamera;
class UArrowComponent;
class UMaterialInstanceDynamic;
class UProperty;
class UTextureRenderTarget2D;

UCLASS()
class HELLONEIGHBORREBORN_API APortalWall : public AStaticMeshActor
{
	GENERATED_BODY()

public:
	APortalWall();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PortalWall")
	UArrowComponent* ArrowComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PortalWall")
	APortalWall* ToWall;

	virtual void Destroyed() override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	FVector Teleport(const FVector& point);
	FVector Teleport2(const FVector& Param);
#if WITH_EDITOR
	virtual void PreEditChange(UProperty* e) override;
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif

private:
	UPROPERTY()
	UMaterialInstanceDynamic* Material;

	UPROPERTY()
	UTextureRenderTarget2D* Texture;

	UPROPERTY()
	APortalCamera* Camera;

	FRotator startRotation;
	AHuman* pHuman;
};
