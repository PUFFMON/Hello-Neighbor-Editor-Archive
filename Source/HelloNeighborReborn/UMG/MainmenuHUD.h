#pragma once

#include "HNTypes.h"
#include "MainmenuHUD.generated.h"

class FGuiPanel;
class UFont;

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
	UFont* NormalFont;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UFont* SmallFont;

	FGuiPanel* m_pPanel;
};
