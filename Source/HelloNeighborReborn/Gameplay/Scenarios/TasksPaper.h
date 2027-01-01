// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/Actor.h"
#include "TasksPaper.generated.h"

class UFont;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UStaticMeshComponent;
class UTexture2D;
class UTextureRenderTarget2D;

/** The list of things to do. The text is drawn onto a texture. */
UCLASS()
class HELLONEIGHBORREBORN_API ATasksPaper : public AActor
{
	GENERATED_BODY()

public:
	ATasksPaper();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Crosses a line out. */
	void SetTask(int32 Index, bool bDone);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TasksPaper")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TasksPaper")
	UFont* Font;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TasksPaper")
	UMaterialInterface* Material;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TasksPaper")
	UTexture2D* BackTexture;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TasksPaper")
	int32 MaterialIndex;

	UPROPERTY()
	UTextureRenderTarget2D* TextureRenderTarget2D;

	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterial;

	TArray<bool> Done;
};
