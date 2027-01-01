// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Gameplay/Objects/FlatActor.h"
#include "Caller.generated.h"

class AActor;
class AElevator;
class UPrimitiveComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ACaller : public AFlatActor
{
	GENERATED_BODY()

public:
	ACaller();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Caller")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Caller")
	AElevator* Elevator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Caller")
	int32 Floor;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void OnAction(AActor* pActionMaker, UPrimitiveComponent* SpecialComponent) override;
};
