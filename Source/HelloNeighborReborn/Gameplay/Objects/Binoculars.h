#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Binoculars.generated.h"

class AHuman;
class UInteractiveComponent;
class UStaticMeshComponent;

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
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BinocularsFOV;

	int32 m_nState;
	float m_fDefaultFOV;
	AHuman* m_pHuman;

private:
	void OnInteractChanged(AActor* pActor);
	void OnChangeMode(EFlatMode OldMode, EFlatMode NewMode);

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void NotZooming();

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void Zooming();
};
