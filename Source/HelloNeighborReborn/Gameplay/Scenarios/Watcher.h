// Rebuilt from Hello Neighbor Alpha 4. Not the original source.
#pragma once

#include "HelloNeighborReborn.h"
#include "Watcher.generated.h"

class ACharacter;

UCLASS()
class HELLONEIGHBORREBORN_API AWatcher : public ACameraActor
{
	GENERATED_BODY()

public:
	AWatcher();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Watcher")
	float MinDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Watcher")
	float MaxDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Watcher")
	float MaxMoveSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Watcher")
	float MoveAccel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Watcher")
	float MaxRotationSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Watcher")
	float RotationAccel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Watcher")
	float Time;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Watcher")
	void Pursue(ACharacter* pCharacter);

	UFUNCTION(BlueprintCallable, Category = "Watcher")
	void Pursue2(const FVector& point, ACharacter* pCharacter);

	enum E_STATE
	{
		ES_NONE,
		ES_WATCH,
	};

private:
	E_STATE state;
	float curMoveSpeed;
	float curRotationSpeed;
	float timer;
	ACharacter* pCharacter;
	FVector CalcTargetLocation();
	FRotator CalcTargetRotation();
};
