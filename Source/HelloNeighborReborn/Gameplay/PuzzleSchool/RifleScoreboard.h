// ARifleScoreboard: size 0x510 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "RifleScoreboard.generated.h"

class UFont;
class UMaterialInstanceDynamic;
class UStaticMeshComponent;
class UTextureRenderTarget2D;

// The score board of the school shooting range: the score (three digits, while powered) is drawn into a render
// target shown by the material MaterialIndex (its "Texture" parameter)
UCLASS()
class HELLONEIGHBORREBORN_API ARifleScoreboard : public AElectric
{
	GENERATED_BODY()

public:
	ARifleScoreboard();

	virtual void BeginDestroy() override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Sets and draws the score
	void SetScore(int32 Score);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UFont* Font;   // 0x4E0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaterialIndex;   // 0x4E8

private:
	UPROPERTY()
	UTextureRenderTarget2D* TextureRenderTarget2D;   // 0x4F0

public:

private:
	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterial;   // 0x4F8

public:
	int32 m_nScore;   // 0x500


};
