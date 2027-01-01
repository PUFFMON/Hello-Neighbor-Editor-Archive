// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Framework/Types.h"
#include "Gameplay/Objects/Door.h"
#include "Exit.generated.h"

class AScenario;

UCLASS()
class HELLONEIGHBORREBORN_API AExit : public ADoor
{
	GENERATED_BODY()

public:
	AExit();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Exit")
	FLocrot Board1Delta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Exit")
	FLocrot Board2Delta;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Exit")
	AScenario* Scenario;
};
