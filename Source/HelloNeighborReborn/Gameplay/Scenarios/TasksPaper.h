// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "GameFramework/Actor.h"
#include "TasksPaper.generated.h"

class UFont;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UStaticMeshComponent;
class UTexture2D;
class UTextureRenderTarget2D;

USTRUCT()
struct FPaperTask
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Task", meta = (MultiLine = "TRUE"))
	FText String;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Task")
	bool bCompleted;

};

UCLASS()
class HELLONEIGHBORREBORN_API ATasksPaper : public AActor
{
	GENERATED_BODY()

public:
	ATasksPaper();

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

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TasksPaper")
	TArray<FPaperTask> Tasks;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY()
	UTextureRenderTarget2D* TextureRenderTarget2D;

	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterial;
};
