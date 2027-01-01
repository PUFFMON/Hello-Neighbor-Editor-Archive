// AScenario2: size 0x460 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "Scenario2.generated.h"

// The second day: the steps of m_nState, each ended by a matinee's end (OnMatineeEnd) or by what the player does
// (Tick); the action skips the matinee playing (OnActionPressed):
//   1 Matine1 -> 2 Matine2 -> 3 the run label, waiting for VolumeWalking -> 4 Matine2Part2 -> 5 Matine3 (the cupboard
//   hidden) -> 6 the player at PreCupboardPoint, the cupboard matinee, the Neighbor walking by (PreCupboardPoint, a
//   look around, ExitPoint); waiting for the player to hide in the cupboard -> 7 hidden, waiting for him to come out
//   -> 8 the tease matinee, waiting for VolumeEye -> 9 MatineEye -> 10 he attacks from ExitPoint -> 12 the player
//   caught: the hurl-out matinee's end restores the level. VolumeAttack at 8 makes him attack (11).
// The Neighbor's part (m_nSosedState): 2 he attacks once he sees the player (the hiding time of step 6 is up), 5
// attacking; the player caught while he attacks (but in step 10): everything back to step 5 (the inventory emptied,
// the cupboard reset).
UCLASS()
class HELLONEIGHBORREBORN_API AScenario2 : public AScenario
{
	GENERATED_BODY()

public:
	AScenario2();

	virtual void BeginPlay() override;
	virtual void Destroyed() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FScenario2Data Data;   // 0x3A8

	// The step of the scenario
	int32 m_nState;   // 0x448
	// The Neighbor's part
	int32 m_nSosedState;   // 0x44C
	// How long the player may stay out of the cupboard before he attacks (step 6)
	float m_fTime;   // 0x450
	// AHuman::OnActionPressed bound to OnActionPressed
	FDelegateHandle m_hAction;   // 0x458

private:
	UFUNCTION()
	void OnCupboardMatineeEnd();   // flags 0x00040401, parms 0x0

private:
	UFUNCTION()
	void OnMatineeEnd();   // flags 0x00040401, parms 0x0

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	virtual void Skip() override;   // flags 0x04020400, parms 0x0

protected:
	virtual void NotifyStart() override;

private:
	// AHuman::OnActionPressed: skips the matinee playing (to its end)
	void OnActionPressed(bool& bTaken);
	// The Neighbor attacks (from ExitPoint: bTeleport)
	void SosedAttack(bool bTeleport);
	// The Neighbor waits (the tutorial state, a demo of one endless wait)
	void SosedTutorial();
};
