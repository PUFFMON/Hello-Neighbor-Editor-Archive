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

	bool CheckEnterBack(const FVector& Location);
	bool CheckEnterFront(const FVector& Location);
	FVector GetFrontVector();
	FRotator GetFrontView();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMeshComponent;
};
