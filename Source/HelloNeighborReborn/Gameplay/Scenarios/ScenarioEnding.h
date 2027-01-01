// AScenarioEnding: size 0x3F0 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "Gameplay/Scenarios/Scenario.h"
#include "ScenarioEnding.generated.h"

class AActor;

// The ending: the player's view moves in half a second from where he is to the ending view (no input, no movement,
// the object in his hands gone, the music off); there the player and RemoveObjects are destroyed and the scenario
// Blueprint plays "Ending", whose end opens the main menu
UCLASS()
class HELLONEIGHBORREBORN_API AScenarioEnding : public AScenario
{
	GENERATED_BODY()

public:
	AScenarioEnding();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AActor*> RemoveObjects;   // 0x3A8

	// 1 the view moving, 2 the matinee
	int32 m_nState;   // 0x3B8
	// How far the view moved (0 to 1)
	float m_fAlpha;   // 0x3BC
	// The eye and the view, at the start and at the end
	FVector m_vStartLocation;   // 0x3C0
	FVector m_vTargetLocation;   // 0x3CC
	FRotator m_rStartRotation;   // 0x3D8
	FRotator m_rTargetRotation;   // 0x3E4

protected:
	virtual void NotifyFinish(const FString& tag) override;
	virtual void NotifyStart() override;
};
