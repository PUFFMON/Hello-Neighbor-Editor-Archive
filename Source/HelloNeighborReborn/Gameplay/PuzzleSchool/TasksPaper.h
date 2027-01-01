// ATasksPaper: size 0x3D0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "TasksPaper.generated.h"

class UFont;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UStaticMeshComponent;
class UTexture2D;
class UTextureRenderTarget2D;

// A paper listing tasks: every frame the tasks are written (in black, one under the other) into a render target
// shown by its material MaterialIndex (Material's "Texture" parameter); the completed ones are struck through
UCLASS()
class HELLONEIGHBORREBORN_API ATasksPaper : public AActor
{
	GENERATED_BODY()

public:
	ATasksPaper();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x388

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UFont* Font;   // 0x390

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* Material;   // 0x398

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* BackTexture;   // 0x3A0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaterialIndex;   // 0x3A8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FPaperTask> Tasks;   // 0x3B0

private:
	UPROPERTY()
	UTextureRenderTarget2D* TextureRenderTarget2D;   // 0x3C0

public:

private:
	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterial;   // 0x3C8

public:

};
