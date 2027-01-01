#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "DoorPart.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ADoorPart : public AFlatActor
{
	GENERATED_BODY()

public:
	ADoorPart();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* StaticMeshComponent;
};
