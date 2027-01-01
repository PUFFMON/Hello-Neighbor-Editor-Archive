// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/Electric.h"
#include "AI/Navigation/NavRelevantInterface.h"
#include "Mechanic.generated.h"

class UStaticMeshComponent;

enum EMechanicState
{
	MS_None,
	MS_Forward,
	MS_Backward,
	MS_AtStart,
	MS_AtEnd,
};

/** Something that moves when it gets power, like the gate or the grave. */
UCLASS()
class HELLONEIGHBORREBORN_API AMechanic : public AElectric, public INavRelevantInterface
{
	GENERATED_BODY()

public:
	AMechanic();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// INavRelevantInterface
	virtual void GetNavigationData(FNavigationRelevantData& Data) const override;
	virtual FBox GetNavigationBounds() const override;

	void Init();
	void OnTurnOn();
	void OnTurnOff();
	void OnSetOn();
	void OnSetOff();


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mechanic")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mechanic")
	FVector DeltaLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mechanic")
	FRotator DeltaRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mechanic")
	float ActionTime;

	EMechanicState State;
	/** Where it was placed. */
	FVector StartLocation;
	FRotator StartRotation;
	/** 0 = start, 1 = moved by DeltaLocation and DeltaRotation. */
	float Blend;
};
