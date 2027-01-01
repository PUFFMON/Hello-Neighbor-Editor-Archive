// Rebuilt from Hello Neighbor Alpha 1. Not the original source.

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Caller.generated.h"

class AElevator;
class UActionComponent;
class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ACaller : public AFlatActor
{
	GENERATED_BODY()

public:
	ACaller();

	void OnAction(AActor* User, UPrimitiveComponent* HitComponent);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Caller")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Caller")
	AElevator* Elevator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Caller")
	int32 Floor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Caller")
	UActionComponent* ActionComponent;
};
