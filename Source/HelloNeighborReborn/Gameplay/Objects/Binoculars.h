// ABinoculars: size 0x4F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Binoculars.generated.h"

class AHuman;
class UInteractiveComponent;
class UStaticMeshComponent;

// Binoculars: used while held the player's view zooms to BinocularsFOV (the cursor hidden) until used again or put away
UCLASS()
class HELLONEIGHBORREBORN_API ABinoculars : public AFlatActor
{
	GENERATED_BODY()

public:
	ABinoculars();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void RefreshGameData() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BinocularsFOV;   // 0x4D8

	// 0: not zooming, 1: zooming
	int32 m_nState;   // 0x4DC
	// The player's field of view before zooming
	float m_fDefaultFOV;   // 0x4E0
	AHuman* m_pHuman;   // 0x4E8

private:
	void OnInteractChanged(AActor* pActor);
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);


public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void NotZooming();   // flags 0x08020800, parms 0x0

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void Zooming();   // flags 0x08020800, parms 0x0
};
