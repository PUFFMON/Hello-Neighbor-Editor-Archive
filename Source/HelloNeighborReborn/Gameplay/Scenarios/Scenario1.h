// AScenario1: size 0x470 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "Scenario1.generated.h"

// The first day (the tutorial): the steps of m_nState, each started by a matinee's end (OnMatineeEnd), the player's
// action (OnHumanAction) or what he does (Tick):
//   1 the arrival (Matine1) -> 2 at the car: the action plays Matine2 -> 3 its end: the tasks paper -> 4 into
//   VolumeStone: the stone appears -> 6 the stone in the hands: Matine3 -> 5 its end: the raven -> 7 it dropped the key
//   -> 8 the key in the hands -> 9 the lock open -> 12 a second later: Matine4 -> 13 its end -> 14 the crowbar in the
//   hands -> 10 the nail pulled -> 11 the action plays Matine5 -> 15 its end: the door opens -> 16 a moving thing in
//   VolumeHouse: Matine6 -> 17 its end: level_1
UCLASS()
class HELLONEIGHBORREBORN_API AScenario1 : public AScenario
{
	GENERATED_BODY()

public:
	AScenario1();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FScenario1Data Data;   // 0x3A8

	// The step of the scenario
	int32 m_nState;   // 0x468
	// The wait after the lock opens
	float m_fTime;   // 0x46C

private:
	UFUNCTION()
	void OnMatineeEnd();   // flags 0x00040401, parms 0x0

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	virtual void Skip() override;   // flags 0x04020400, parms 0x0

protected:
	virtual void NotifyStart() override;

private:
	// AHuman::OnActionReleased: at the car and at the door the action plays the next matinee
	void OnHumanAction(bool& bTaken);
};
