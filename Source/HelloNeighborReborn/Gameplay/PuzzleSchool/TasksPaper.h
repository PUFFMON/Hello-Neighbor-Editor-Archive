#pragma once

#include "HNTypes.h"
#include "TasksPaper.generated.h"

class UFont;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UStaticMeshComponent;
class UTexture2D;
class UTextureRenderTarget2D;

UCLASS()
class HELLONEIGHBORREBORN_API ATasksPaper : public AActor
{
	GENERATED_BODY()

public:
	ATasksPaper();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UFont* Font;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* Material;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* BackTexture;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaterialIndex;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FPaperTask> Tasks;

private:
	UPROPERTY()
	UTextureRenderTarget2D* TextureRenderTarget2D;

public:

private:
	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterial;

public:
};
