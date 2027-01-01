// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/Components/FlatTypes.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Binoculars.generated.h"

class AActor;
class AHuman;
class APlayerCameraManager;
class UInteractiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ABinoculars : public AFlatActor
{
	GENERATED_BODY()

public:
	ABinoculars();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	enum EState
	{
		NOT_ZOOMING,
		ZOOMING,
	};

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void Zooming();

	UFUNCTION(BlueprintImplementableEvent, Category = "HelloNeighbor")
	void NotZooming();

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& e) override;
#endif

private:
	void OnInteractChange(AActor* pInteractMaker);
	void OnChangeMode(EFlatMode oldMode, EFlatMode newMode);
	virtual void RefreshGameData() override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Binoculars")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Binoculars")
	UInteractiveComponent* InteractiveComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Binoculars")
	float BinocularsFOV;


private:
	EState m_eState;
	float m_fDefaultFOV;
	AHuman* m_pHuman;
};
