// AMainmenuHUD: size 0x4A0 in the original build, class flags 0x2090028C, config Game

#pragma once

#include "HNTypes.h"
#include "MainmenuHUD.generated.h"

class FGuiPanel;
class UFont;

// The HUD of the main menu level: a panel of windows starting with the main window (the gesture manager spawned for
// the buttons, the mouse cursor shown)
UCLASS()
class HELLONEIGHBORREBORN_API AMainmenuHUD : public AHUD
{
	GENERATED_BODY()

public:
	AMainmenuHUD();

	virtual void BeginDestroy() override;
	virtual void BeginPlay() override;
	virtual void DrawHUD() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UFont* NormalFont;   // 0x488

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UFont* SmallFont;   // 0x490

	FGuiPanel* m_pPanel;   // 0x498
};
