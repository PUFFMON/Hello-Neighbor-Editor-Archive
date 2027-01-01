// AWatcher: size 0x790 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "Watcher.generated.h"

class ACharacter;

// A camera the view switches to for Time seconds: Pursue puts it behind the character and follows it (at MinDistance
// to MaxDistance from its head, 20 over it, accelerating by MoveAccel up to MaxMoveSpeed) looking at it; Pursue2 puts
// it at the character's head looking at a point. The view goes back to the player when the time is over
UCLASS()
class HELLONEIGHBORREBORN_API AWatcher : public ACameraActor
{
	GENERATED_BODY()

public:
	AWatcher();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinDistance;   // 0x758

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxDistance;   // 0x75C

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxMoveSpeed;   // 0x760

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MoveAccel;   // 0x764

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxRotationSpeed;   // 0x768

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RotationAccel;   // 0x76C

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Time;   // 0x770

	// 1: watching (from Pursue/Pursue2 on; it does not go back)
	int32 m_nState;   // 0x774
	float m_fMoveSpeed;   // 0x778
	// (set to 0, not used)
	float m_fRotationSpeed;   // 0x77C
	// Until the view goes back to the player
	float m_fTimer;   // 0x780
	// The character followed (Pursue)
	ACharacter* m_pCharacter;   // 0x788

private:
	// Where to follow the character from: on the line from its head through the camera, MinDistance to MaxDistance
	// from the head, 20 over the character
	FVector CalcLocation();
	// Looking at the character
	FRotator CalcRotation();


public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void Pursue(ACharacter* pCharacter);   // flags 0x04020401, parms 0x8

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void Pursue2(const FVector& point, ACharacter* pCharacter);   // flags 0x04C20401, parms 0x18
};
