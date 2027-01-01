// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/Electric.h"
#include "Switcher.generated.h"

class UActionComponent;
class UStaticMeshComponent;

enum ESwitcherState
{
	SS_On,
	SS_TurningOn,
	SS_Off,
	SS_TurningOff,
};

UCLASS()
class HELLONEIGHBORREBORN_API ASwitcher : public AElectric
{
	GENERATED_BODY()

public:
	ASwitcher();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void OnAction(AActor* User, UPrimitiveComponent* HitComponent);
	void OnCollide(AActor* OtherActor, const FVector& Impulse, const FHitResult& Hit);

	void SaveSwitcherState(int32 Slot);
	void LoadSwitcherState(int32 Slot, bool bReset);
	void CompareSwitcherState(int32 Slot, bool& bSame);
	void SerializeSwitcher(FArchive& Ar);

	void SetOn();
	void SetOff();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switcher")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switcher")
	UStaticMeshComponent* PartComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switcher")
	UActionComponent* ActionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switcher")
	FLocrot Delta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switcher")
	float Time;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switcher")
	FSound OffSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switcher")
	FSound OnSound;

	ESwitcherState State;
	/** The two remembered states, see UHelperComponent. */
	bool bSavedOff[2];
	/** Where the moving part was placed. This is the position for "off". */
	FVector StartLocation;
	FRotator StartRotation;
	/** 0 = off, 1 = on. */
	float Blend;
};
