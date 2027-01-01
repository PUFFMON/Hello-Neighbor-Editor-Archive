// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "HideHumanComponent.generated.h"

class ACharacter;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class HELLONEIGHBORREBORN_API UHideHumanComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHideHumanComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HideHuman")
	FVector LocationDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HideHuman")
	FVector EyesDelta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HideHuman")
	FRotator HideDirection;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HideHuman")
	float TargetPitch;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HideHuman")
	bool bDownFirst;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HideHuman")
	bool bActual;

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	FVector CalcLocation();
	bool CheckOpportunity(ACharacter* pCharacter);
};
