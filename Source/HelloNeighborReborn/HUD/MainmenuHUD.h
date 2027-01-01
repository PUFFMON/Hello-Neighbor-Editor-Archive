// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "GameFramework/HUD.h"
#include "MainmenuHUD.generated.h"

class FHudPages;
class UFont;

UCLASS()
class HELLONEIGHBORREBORN_API AMainmenuHUD : public AHUD
{
	GENERATED_BODY()

public:
	AMainmenuHUD();
	virtual void BeginPlay() override;
	virtual void BeginDestroy() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void DrawHUD() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MainmenuHUD")
	UFont* NormalFont;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MainmenuHUD")
	UFont* SmallFont;

	FHudPages* Pages;
};
