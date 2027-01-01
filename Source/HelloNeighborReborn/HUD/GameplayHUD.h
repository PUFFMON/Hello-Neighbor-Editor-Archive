// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/HUD.h"
#include "GameplayHUD.generated.h"

class FHudImage;
class FHudInventoryPage;
class FHudWidget;
class UTexture;

UCLASS()
class HELLONEIGHBORREBORN_API AGameplayHUD : public AHUD
{
	GENERATED_BODY()

public:
	AGameplayHUD(const FObjectInitializer& ObjectInitializer);

	virtual void BeginPlay() override;
	virtual void BeginDestroy() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void DrawHUD() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameplayHUD")
	UTexture* CrossTexture;

	/** Parent of pictures that cover the screen, like the binoculars of the intro. */
	FHudWidget* Pictures;

	/** The older inventory; nothing is ever put into it. */
	FHudInventoryPage* InventoryPage;

	/** Hidden during the cutscenes. */
	FHudImage* Cross;
};
