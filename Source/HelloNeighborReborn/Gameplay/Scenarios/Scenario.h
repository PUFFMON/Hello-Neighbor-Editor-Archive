// AScenario: size 0x3A8 in the original build, class flags 0x20900080, config Engine

#pragma once

#include "HNTypes.h"
#include "Scenario.generated.h"

class AHelloNeighborRebornGameMode;
class AHuman;
class ASosed;

// A scripted sequence of a level: the level Blueprint calls Start, the scenario Blueprint plays its matinees
// (StartMatine) and reports the ends (OnFinishMatine); the native classes run the steps (NotifyStart, NotifyFinish,
// Tick)
UCLASS()
class HELLONEIGHBORREBORN_API AScenario : public AActor
{
	GENERATED_BODY()

public:
	AScenario();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 DreamIndex;   // 0x388

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void OnFinishMatine(const FString& tag);   // flags 0x04020401, parms 0x10

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	virtual void Skip();   // flags 0x04020400, parms 0x0

public:
	UFUNCTION(BlueprintCallable, Category = "Default")
	void Start();   // flags 0x04020401, parms 0x0

public:
	UFUNCTION(BlueprintImplementableEvent, Category = "Default")
	void StartMatine(const FString& tag);   // flags 0x08020800, parms 0x10

protected:
	// A matinee of the scenario Blueprint ended (OnFinishMatine with its tag)
	virtual void NotifyFinish(const FString& tag);
	// The scenario starts (Start)
	virtual void NotifyStart();

	AHelloNeighborRebornGameMode* GetGameMode();

	AHuman* m_pHuman;   // 0x390
	ASosed* m_pSosed;   // 0x398
	// Start was called
	bool m_bStarted;   // 0x3A0
};
