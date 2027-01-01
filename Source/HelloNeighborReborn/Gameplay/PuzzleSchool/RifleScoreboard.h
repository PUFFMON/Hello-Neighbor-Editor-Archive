// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "RifleScoreboard.generated.h"

class UFont;
class UMaterialInstanceDynamic;
class UStaticMeshComponent;
class UTextureRenderTarget2D;

UCLASS()
class HELLONEIGHBORREBORN_API ARifleScoreboard : public AElectric
{
	GENERATED_BODY()

public:
	ARifleScoreboard();
	virtual void BeginPlay() override;

	/** Power on or off: draws the number again. */
	void Refresh();
	void SetScore(int32 NewScore);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleScoreboard")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleScoreboard")
	UFont* Font;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RifleScoreboard")
	int32 MaterialIndex;

	UPROPERTY()
	UTextureRenderTarget2D* TextureRenderTarget2D;

	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterial;

	int32 Score;
};
