#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "ChildPapep.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API AChildPapep : public AFlatActor
{
	GENERATED_BODY()

public:
	AChildPapep();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bAircraft;
};
