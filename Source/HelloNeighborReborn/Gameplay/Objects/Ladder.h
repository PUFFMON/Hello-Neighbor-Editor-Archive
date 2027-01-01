// ALadder: size 0x4D0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/FlatActor.h"
#include "Ladder.generated.h"

class UStaticMeshComponent;

UCLASS()
class HELLONEIGHBORREBORN_API ALadder : public AFlatActor
{
	GENERATED_BODY()

public:
	ALadder();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// The location is behind the ladder (within 20 degrees of straight behind its center)
	bool CheckEnterBack(const FVector& Location);
	// The location is in front of the ladder (within 20 degrees of straight in front of its center)
	bool CheckEnterFront(const FVector& Location);
	// The direction out of the ladder (horizontal)
	FVector GetFrontVector();
	// The rotation of a player facing the ladder
	FRotator GetFrontView();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;   // 0x4C8

};
