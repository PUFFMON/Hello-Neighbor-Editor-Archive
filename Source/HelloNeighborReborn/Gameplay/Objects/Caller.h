// ACaller: size 0x4F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Caller.generated.h"

class AElevator;
class UActionComponent;
class UStaticMeshComponent;

// An elevator call button: calls Elevator to Floor while the elevator has electricity
UCLASS()
class HELLONEIGHBORREBORN_API ACaller : public AFlatActor
{
	GENERATED_BODY()

public:
	ACaller();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AElevator* Elevator;   // 0x4D0

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Floor;   // 0x4D8

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UActionComponent* ActionComponent;   // 0x4E0

private:
	void OnAction(AActor* pActor, UPrimitiveComponent* pComponent);

};
