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

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AElevator* Elevator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Floor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);
};
