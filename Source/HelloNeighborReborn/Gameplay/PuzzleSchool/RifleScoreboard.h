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

	virtual void BeginDestroy() override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void SetScore(int32 Score);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UFont* Font;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaterialIndex;

private:
	UPROPERTY()
	UTextureRenderTarget2D* TextureRenderTarget2D;

public:

private:
	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterial;

public:
	int32 m_nScore;
};
