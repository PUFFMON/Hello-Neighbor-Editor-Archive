#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Dummy.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ADummy : public AFlatActor
{
	GENERATED_BODY()

public:
	ADummy();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;
};
