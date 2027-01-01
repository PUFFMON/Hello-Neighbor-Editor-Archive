// AGameplayHUD: size 0x4A8 in the original build, class flags 0x2090028C, config Game

#pragma once

#include "HNTypes.h"
#include "GameplayHUD.generated.h"

class FGuiInventory;
class FGuiMap;
class FGuiNode;
class UTexture;

// The HUD of the game: a root node for the gameplay (UBehRunning shows its final image on it) and the inventory around
// the cross, drawn; the floor map is ticked, never drawn
UCLASS()
class HELLONEIGHBORREBORN_API AGameplayHUD : public AHUD
{
	GENERATED_BODY()

public:
	AGameplayHUD(const FObjectInitializer& ObjectInitializer);

	virtual void BeginDestroy() override;
	virtual void BeginPlay() override;
	virtual void DrawHUD() override;
	virtual void Tick(float DeltaSeconds) override;

	FGuiNode* GetRoot();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture* CrossTexture;   // 0x488

	FGuiNode* m_pRoot;   // 0x490
	FGuiInventory* m_pInventory;   // 0x498
	FGuiMap* m_pMap;   // 0x4A0
};
