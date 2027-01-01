#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Simple.generated.h"

class AFlatActor;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ASimple : public AFlatActor
{
	GENERATED_BODY()

public:
	ASimple();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<AFlatActor> Class;
};
