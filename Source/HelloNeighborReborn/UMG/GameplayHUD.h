#pragma once

#include "HNTypes.h"
#include "GameplayHUD.generated.h"

class FGuiInventory;
class FGuiMap;
class FGuiNode;
class UTexture;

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
	UTexture* CrossTexture;

	FGuiNode* m_pRoot;
	FGuiInventory* m_pInventory;
	FGuiMap* m_pMap;
};
