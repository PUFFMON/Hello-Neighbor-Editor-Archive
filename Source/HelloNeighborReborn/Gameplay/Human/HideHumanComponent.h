#pragma once

#include "HNTypes.h"
#include "HideHumanComponent.generated.h"

class AHuman;

UCLASS()
class HELLONEIGHBORREBORN_API UHideHumanComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHideHumanComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	bool CheckHuman(AHuman* pHuman);
	FVector CalcBodyLocation();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector LocationDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector EyesDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator HideDirection;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TargetPitch;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bDownFirst;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bActual;
};
