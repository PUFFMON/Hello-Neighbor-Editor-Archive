#pragma once

#include "HNTypes.h"
#include "Watcher.generated.h"

class ACharacter;

UCLASS()
class HELLONEIGHBORREBORN_API AWatcher : public ACameraActor
{
	GENERATED_BODY()

public:
	AWatcher();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxMoveSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MoveAccel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxRotationSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RotationAccel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Time;

	int32 m_nState;
	float m_fMoveSpeed;
	float m_fRotationSpeed;
	float m_fTimer;
	ACharacter* m_pCharacter;

private:
	FVector CalcLocation();
	FRotator CalcRotation();

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void Pursue(ACharacter* pCharacter);

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void Pursue2(const FVector& point, ACharacter* pCharacter);
};
