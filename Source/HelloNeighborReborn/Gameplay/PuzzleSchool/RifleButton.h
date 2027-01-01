// ARifleButton: size 0x5B0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Objects/Switcher.h"
#include "RifleButton.generated.h"

class ACockshot;
class ARifleScoreboard;
class UBoxComponent;

// The shooting range button: the rounds spawn their targets (Spawns, one after the other with their pause) running in
// the back zones; once a round's targets are down a 2 second pause starts the next one, and after the last the tube
// gives the best award the score board's score reached. Nothing in the native code starts it (m_nState stays 0) and
// m_nTarget is not set back for the next round
UCLASS()
class HELLONEIGHBORREBORN_API ARifleButton : public ASwitcher
{
	GENERATED_BODY()

public:
	ARifleButton();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Back1Zone;   // 0x558

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Back2Zone;   // 0x560

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FRoundAward> Awards;   // 0x568

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FRoundData> Rounds;   // 0x578

	// 0: off, 1: waiting for the targets to be down and the pause, 2: spawning the round's targets
	int32 m_nState;   // 0x588
	float m_fTimer;   // 0x58C
	// The next spawn of the round
	int32 m_nTarget;   // 0x590
	int32 m_nRound;   // 0x594
	// The targets still up
	TArray<ACockshot*> m_Cockshots;   // 0x598
	// The score board connected to the button (found at BeginPlay)
	ARifleScoreboard* m_pScoreboard;   // 0x5A8

};
