// UHideHumanComponent: size 0x100 in the original build, class flags 0x20B00080, config Engine

#pragma once

#include "HNTypes.h"
#include "HideHumanComponent.generated.h"

class AHuman;

// A place where the player can hide (under a table): where he goes and looks from
UCLASS()
class HELLONEIGHBORREBORN_API UHideHumanComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHideHumanComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Whether the player can hide here from where he stands: his feet below the top of the owner + 20, and (with a
	// HideDirection) coming from that side
	bool CheckHuman(AHuman* pHuman);
	// Where the player's body goes: LocationDelta in the owner's space
	FVector CalcBodyLocation();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector LocationDelta;   // 0xD0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector EyesDelta;   // 0xDC

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator HideDirection;   // 0xE8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TargetPitch;   // 0xF4

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bDownFirst;   // 0xF8 mask 0xFF

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bActual;   // 0xF9 mask 0xFF

};
