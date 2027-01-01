// ASimple: size 0x4E0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Simple.generated.h"

class AFlatActor;
class UStaticMeshComponent;

// A simple physics object; small (less than two sides over 30) it lets the third game trace channel through
UCLASS()
class HELLONEIGHBORREBORN_API ASimple : public AFlatActor
{
	GENERATED_BODY()

public:
	ASimple();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<AFlatActor> Class;   // 0x4D0

};
